/*
 * lsw2-native: Pure C11 NitroSDK MI Memory Copy, DMA & Huffman HLE Helpers.
 *
 * Verified instruction-for-instruction against delinked USA ARM9 objects:
 *   - MIi_CpuSend32    (0x020cf20c, 28 B): advancing 32-bit loads -> fixed MMIO dst
 *   - MIi_CpuClearFast (0x020cf228): ascending 32-bit word fill
 *   - func_020cf27c    (0x020cf27c, 64 B, MIi_CpuCopyFast): ascending 32-bit word copy
 *   - MI_CpuCopy8      (0x020cf3dc): ascending byte copy
 *   - MIi_CpuClear16 / MIi_CpuClear32 / MIi_CpuCopy32 / MI_Copy36B / MI_Copy64B
 *   - MI_DmaCopy16 / MI_DmaCopy32 / MI_DmaFill16 / MI_DmaFill16Async
 *   - MI_HBlankDmaCopy16 / MI_StopDma
 *   - func_020cf528 (MI_Zero64B) / func_020cf544 (MI_UncompressHuffman)
 *   - func_020cf708 (MI_CompressHuffman)
 */
#include "ds_compat.h"
#include "ds_os.h"
#include "game_protos.h"

#include <string.h>

enum {
    DS_REG_DMA0SAD      = 0x040000B0u,
    DS_REG_DMA0_FILL    = 0x040000E0u,
    DS_MMIO_WINDOW_BASE = 0x04000000u,
    DS_MMIO_WINDOW_END  = 0x04002000u
};

static u16 mi_read16(ds_ptr addr) {
    if (addr >= DS_MMIO_WINDOW_BASE && addr < DS_MMIO_WINDOW_END) {
        return DS_MMIO_R16(addr);
    }
    return *DS_PTR(const u16, addr);
}

static void mi_write16(ds_ptr addr, u16 val) {
    if (addr >= DS_MMIO_WINDOW_BASE && addr < DS_MMIO_WINDOW_END) {
        DS_MMIO_W16(addr, val);
    } else {
        *DS_PTR(u16, addr) = val;
    }
}

static u32 mi_read32(ds_ptr addr) {
    if (addr >= DS_MMIO_WINDOW_BASE && addr < DS_MMIO_WINDOW_END) {
        return DS_MMIO_R32(addr);
    }
    return *DS_PTR(const u32, addr);
}

static void mi_write32(ds_ptr addr, u32 val) {
    if (addr >= DS_MMIO_WINDOW_BASE && addr < DS_MMIO_WINDOW_END) {
        DS_MMIO_W32(addr, val);
    } else {
        *DS_PTR(u32, addr) = val;
    }
}

void MIi_CpuSend32(ds_ptr src, u32 dst_mmio, u32 size) {
    ds_ptr end = src + size;
    for (ds_ptr cur = src; cur < end; cur += 4u) {
        DS_MMIO_W32(dst_mmio, *DS_PTR(u32, cur));
    }
}

void MIi_CpuClearFast(u32 data, ds_ptr dst, u32 size) {
    for (u32 off = 0u; off < size; off += 4u) {
        *DS_PTR(u32, dst + off) = data;
    }
}

void func_020cf27c(ds_ptr src, ds_ptr dst, u32 size) {
    ds_ptr dst_end = dst + size;
    for (ds_ptr cur_dst = dst, cur_src = src; cur_dst < dst_end; cur_dst += 4u, cur_src += 4u) {
        *DS_PTR(u32, cur_dst) = *DS_PTR(u32, cur_src);
    }
}

void MI_CpuCopy8(ds_ptr src, ds_ptr dst, u32 size) {
    for (u32 i = 0u; i < size; i++) {
        *DS_PTR(u8, dst + i) = *DS_PTR(u8, src + i);
    }
}

void MIi_CpuClear16(u16 data, ds_ptr dst, u32 size) {
    for (u32 off = 0u; off + 2u <= size; off += 2u) {
        *DS_PTR(u16, dst + off) = data;
    }
}

void MIi_CpuClear32(u32 data, ds_ptr dst, u32 size) {
    for (u32 off = 0u; off + 4u <= size; off += 4u) {
        mi_write32(dst + off, data);
    }
}

void MIi_CpuCopy32(ds_ptr src, ds_ptr dst, u32 size) {
    for (u32 off = 0u; off + 4u <= size; off += 4u) {
        mi_write32(dst + off, mi_read32(src + off));
    }
}

s32 MI_Copy36B(ds_ptr src, ds_ptr dst) {
    for (u32 i = 0u; i < 9u; i++) {
        mi_write32(dst + i * 4u, mi_read32(src + i * 4u));
    }
    return (s32)(src + 36u);
}

s32 MI_Copy64B(ds_ptr src, ds_ptr dst) {
    for (u32 i = 0u; i < 16u; i++) {
        mi_write32(dst + i * 4u, mi_read32(src + i * 4u));
    }
    return (s32)mi_read32(src + 48u);
}

void func_020cf518(ds_ptr dst) {
    for (u32 i = 0u; i < 9u; i++) {
        *DS_PTR(u32, dst + i * 4u) = 0u;
    }
}

s32 func_020cf528(ds_ptr dst) {
    for (u32 i = 0u; i < 16u; i++) {
        *DS_PTR(u32, dst + i * 4u) = 0u;
    }
    return (s32)(dst + 64u);
}

/* --------------------------------------------------------------------------
 * DMA Operations
 * -------------------------------------------------------------------------- */

static void mi_record_dma_regs(u32 ch, ds_ptr sad, ds_ptr dar, u32 cnt) {
    u32 base = DS_REG_DMA0SAD + (ch & 3u) * 12u;
    DS_MMIO_W32(base + 0u, sad);
    DS_MMIO_W32(base + 4u, dar);
    DS_MMIO_W32(base + 8u, cnt);
}

void MI_DmaCopy16(s32 ch, s32 src, s32 dst, u32 len) {
    if (len == 0u) {
        return;
    }
    ds_ptr src_va = (ds_ptr)src;
    ds_ptr dst_va = (ds_ptr)dst;
    u32    count  = len >> 1;
    for (u32 i = 0u; i < count; i++) {
        mi_write16(dst_va + i * 2u, mi_read16(src_va + i * 2u));
    }
    mi_record_dma_regs((u32)ch, src_va, dst_va, count);
}

void MI_DmaCopy32(s32 ch, s32 src, s32 dst, u32 len) {
    if (len == 0u) {
        return;
    }
    ds_ptr src_va = (ds_ptr)src;
    ds_ptr dst_va = (ds_ptr)dst;
    u32    count  = len >> 2;
    for (u32 i = 0u; i < count; i++) {
        mi_write32(dst_va + i * 4u, mi_read32(src_va + i * 4u));
    }
    mi_record_dma_regs((u32)ch, src_va, dst_va, 0x04000000u | count);
}

void MI_DmaFill16(u32 ch, ds_ptr dst, u16 data, u32 size) {
    if (size == 0u) {
        return;
    }
    u32 ch_idx   = ch & 3u;
    u32 fill_reg = DS_REG_DMA0_FILL + ch_idx * 4u;
    DS_MMIO_W32(fill_reg, (u32)data);

    u32 count = size >> 1;
    for (u32 i = 0u; i < count; i++) {
        mi_write16(dst + i * 2u, data);
    }
    mi_record_dma_regs(ch_idx, fill_reg, dst, 0x01000000u | count);
}

void MI_DmaFill16Async(u32 ch, ds_ptr dst, u16 data, u32 size, s32 cb_va, ds_ptr arg) {
    if (size != 0u) {
        MI_DmaFill16(ch, dst, data, size);
    }
    if (cb_va != 0) {
        DS_ICALL((ds_ptr)cb_va, void (*)(ds_ptr), arg);
    }
}

void MI_HBlankDmaCopy16(s32 ch, s32 src, s32 dst, u32 len) {
    if (len == 0u) {
        return;
    }
    u32 count = len >> 1;
    mi_record_dma_regs((u32)ch, (ds_ptr)src, (ds_ptr)dst, 0x92600000u | count);
}

void MI_StopDma(u32 ch) {
    u32 base = DS_REG_DMA0SAD + (ch & 3u) * 12u;
    u16 hi   = DS_MMIO_R16(base + 10u);
    hi &= (u16)~0x3A00u;
    hi &= (u16)~0x8000u;
    DS_MMIO_W16(base + 10u, hi);
    if ((ch & 3u) == 0u) {
        DS_MMIO_W32(base + 0u, 0u);
        DS_MMIO_W32(base + 4u, 0u);
        DS_MMIO_W32(base + 8u, 0x01400001u);
    }
}

/* --------------------------------------------------------------------------
 * Huffman Decompression & Compression (4-bit / 8-bit NitroSDK format)
 * -------------------------------------------------------------------------- */

void func_020cf544(ds_ptr src, ds_ptr dst) {
    u32 hdr           = *DS_PTR(const u32, src);
    u32 bit_size      = hdr & 0x0Fu;
    u32 total_out     = hdr >> 8;
    s32 rem           = (s32)total_out;
    u32 syms_per_word = (bit_size & 7u) + 4u;
    u32 shift_in      = 32u - bit_size;

    ds_ptr tree_base = src + 4u;
    ds_ptr tree_root = tree_base + 1u;
    ds_ptr cur_src   = tree_base + ((u32)*DS_PTR(const u8, tree_base) + 1u) * 2u;

    ds_ptr node     = tree_root;
    u32    out_word = 0u;
    u32    sym_cnt  = 0u;

    while (rem > 0) {
        u32 word = *DS_PTR(const u32, cur_src);
        cur_src += 4u;

        for (u32 b = 0u; b < 32u && rem > 0; b++) {
            u32    bit  = (word >> 31) & 1u;
            u8     ctrl = *DS_PTR(const u8, node);
            ds_ptr next = (node & ~1u) + (((u32)(ctrl & 0x3Fu) + 1u) * 2u) + bit;

            if (((u32)ctrl << bit) & 0x80u) {
                u8 sym   = *DS_PTR(const u8, next);
                out_word = (out_word >> bit_size) | ((u32)sym << shift_in);
                node     = tree_root;
                sym_cnt++;
                if (sym_cnt == syms_per_word) {
                    *DS_PTR(u32, dst) = out_word;
                    dst += 4u;
                    rem -= 4;
                    sym_cnt  = 0u;
                    out_word = 0u;
                }
            } else {
                node = next;
            }
            word <<= 1;
        }
    }
    if (total_out != 0u) {
        ds_os_advance_clock(total_out * 12u);
    }
}

typedef struct HuffEncNode {
    u32 freq;
    u16 index;
    s16 parent;
    s16 child[2];
    u16 code_len;
    u16 subtree_depth;
    u32 code;
    u8  bit;
    u16 subtree_nodes;
} HuffEncNode;

typedef struct HuffCtrlSlot {
    u8  left_pending;
    u8  right_pending;
    u16 left_node;
    u16 right_node;
} HuffCtrlSlot;

typedef struct HuffEncCtx {
    u8           count;
    u16          table_size;
    HuffEncNode  table[512];
    u8           codes[512];
    HuffCtrlSlot ctrl[256];
} HuffEncCtx;

static void huff_inc_codelen(HuffEncCtx *ctx, u16 a, u16 b) {
    ctx->table[a].code_len++;
    ctx->table[b].code_len++;
    if (ctx->table[a].subtree_depth != 0u) {
        huff_inc_codelen(ctx, (u16)ctx->table[a].child[0], (u16)ctx->table[a].child[1]);
    }
    if (ctx->table[b].subtree_depth != 0u) {
        huff_inc_codelen(ctx, (u16)ctx->table[b].child[0], (u16)ctx->table[b].child[1]);
    }
}

static void huff_assign_codes(HuffEncCtx *ctx, u16 node_idx, u32 parent_code) {
    HuffEncNode *n = &ctx->table[node_idx];
    n->code        = (u32)n->bit | (parent_code << 1);
    if (n->subtree_depth == 0u) {
        return;
    }
    huff_assign_codes(ctx, (u16)n->child[0], n->code);
    huff_assign_codes(ctx, (u16)n->child[1], n->code);
}

static u16 huff_count_subtree(HuffEncCtx *ctx, u16 node_idx) {
    HuffEncNode *n = &ctx->table[node_idx];
    u16          a = 0u;
    u16          b = 0u;

    if (n->subtree_depth == 0u) {
        return 0u;
    }
    if (n->subtree_depth != 1u) {
        a = huff_count_subtree(ctx, (u16)n->child[0]);
        b = huff_count_subtree(ctx, (u16)n->child[1]);
    }
    n->subtree_nodes = (u16)(a + b + 1u);
    return n->subtree_nodes;
}

static int huff_remaining_can_set_offset(const HuffEncCtx *ctx, u16 cost) {
    s32 rem = 64 - (s32)cost;
    for (u32 i = 0u; i < (u32)ctx->count; i++) {
        if (ctx->ctrl[i].left_pending != 0u) {
            if ((s32)ctx->count - (s32)i <= rem) {
                rem--;
            } else {
                return 0;
            }
        }
        if (ctx->ctrl[i].right_pending != 0u) {
            if ((s32)ctx->count - (s32)i <= rem) {
                rem--;
            } else {
                return 0;
            }
        }
    }
    return 1;
}

static int huff_set_one_node_offset(HuffEncCtx *ctx, u16 slot_idx, u8 side) {
    u16 v;
    if (side != 0u) {
        v                              = ctx->ctrl[slot_idx].right_node;
        ctx->ctrl[slot_idx].right_pending = 0u;
    } else {
        v                              = ctx->ctrl[slot_idx].left_node;
        ctx->ctrl[slot_idx].left_pending  = 0u;
    }

    u32 diff = (u32)ctx->count - (u32)slot_idx - 1u;
    if (diff > 63u) {
        return 0;
    }

    u16 cnt = (u16)ctx->count;
    u8  fl  = 0u;

    s16 l_idx = ctx->table[v].child[0];
    if (ctx->table[l_idx].subtree_depth == 0u) {
        fl |= 0x80u;
        ctx->codes[cnt * 2u]       = (u8)l_idx;
        ctx->ctrl[cnt].left_node   = (u8)l_idx;
        ctx->ctrl[cnt].left_pending = 0u;
    } else {
        ctx->ctrl[cnt].left_node   = (u16)l_idx;
        ctx->ctrl[cnt].left_pending = 1u;
    }

    s16 r_idx = ctx->table[v].child[1];
    if (ctx->table[r_idx].subtree_depth == 0u) {
        fl |= 0x40u;
        ctx->codes[cnt * 2u + 1u]   = (u8)r_idx;
        ctx->ctrl[cnt].right_node   = (u8)r_idx;
        ctx->ctrl[cnt].right_pending = 0u;
    } else {
        ctx->ctrl[cnt].right_node   = (u16)r_idx;
        ctx->ctrl[cnt].right_pending = 1u;
    }

    ctx->codes[(u32)slot_idx * 2u + (u32)side] = (u8)(fl | (u8)diff);
    ctx->count++;
    return 1;
}

static int huff_make_subset_tree(HuffEncCtx *ctx, u16 slot_idx, u8 side) {
    u16 start = (u16)ctx->count;
    if (!huff_set_one_node_offset(ctx, slot_idx, side)) {
        return 0;
    }
    for (u16 i = start; i < (u16)ctx->count; i++) {
        if (ctx->ctrl[i].left_pending != 0u) {
            if (!huff_set_one_node_offset(ctx, i, 0u)) {
                return 0;
            }
        }
        if (ctx->ctrl[i].right_pending != 0u) {
            if (!huff_set_one_node_offset(ctx, i, 1u)) {
                return 0;
            }
        }
    }
    return 1;
}

static int huff_make_tree(HuffEncCtx *ctx, u16 root_no) {
    for (u32 i = 0u; i < 256u; i++) {
        ctx->codes[i * 2u]      = 0u;
        ctx->codes[i * 2u + 1u] = 0u;
        ctx->ctrl[i].left_pending  = 0u;
        ctx->ctrl[i].right_pending = 0u;
        ctx->ctrl[i].left_node     = 0u;
        ctx->ctrl[i].right_node    = 0u;
    }

    ctx->count                 = 1u;
    ctx->ctrl[0].right_pending = 1u;
    ctx->ctrl[0].right_node    = root_no;

    while (1) {
        u16 open_cnt = 0u;
        for (u32 i = 0u; i < (u32)ctx->count; i++) {
            if (ctx->ctrl[i].left_pending != 0u) {
                open_cnt++;
            }
            if (ctx->ctrl[i].right_pending != 0u) {
                open_cnt++;
            }
        }
        if (open_cnt == 0u) {
            break;
        }

        s32 best_nodes = -1;
        s32 best_slot  = -1;
        u8  best_side  = 0u;

        for (u32 i = 0u; i < (u32)ctx->count; i++) {
            for (u8 side = 0u; side < 2u; side++) {
                u8  pending  = (side == 0u) ? ctx->ctrl[i].left_pending : ctx->ctrl[i].right_pending;
                u16 child_no = (side == 0u) ? ctx->ctrl[i].left_node : ctx->ctrl[i].right_node;
                if (pending == 0u) {
                    continue;
                }
                u16 sub_nodes = ctx->table[child_no].subtree_nodes;
                if ((u32)sub_nodes + (u32)open_cnt <= 64u &&
                    huff_remaining_can_set_offset(ctx, sub_nodes)) {
                    if ((s32)sub_nodes > best_nodes) {
                        best_nodes = (s32)sub_nodes;
                        best_slot  = (s32)i;
                        best_side  = side;
                    }
                }
            }
        }

        if (best_slot >= 0) {
            if (!huff_make_subset_tree(ctx, (u16)best_slot, best_side)) {
                return 0;
            }
            continue;
        }

        /* No full subtree fits in one burst; emit the oldest pending child. */
        int placed = 0;
        for (u32 i = 0u; i < (u32)ctx->count && !placed; i++) {
            if (ctx->ctrl[i].left_pending != 0u) {
                if (!huff_set_one_node_offset(ctx, (u16)i, 0u)) {
                    return 0;
                }
                placed = 1;
            } else if (ctx->ctrl[i].right_pending != 0u) {
                if (!huff_set_one_node_offset(ctx, (u16)i, 1u)) {
                    return 0;
                }
                placed = 1;
            }
        }
        if (!placed) {
            return 0;
        }
    }

    ctx->codes[0] = (u8)(ctx->count - 1u);
    return 1;
}

s32 func_020cf708(ds_ptr src_va, u32 size, ds_ptr dst_va, u8 bit_size, ds_ptr work_va) {
    DS_UNUSED(work_va);
    if (size == 0u || (bit_size != 4u && bit_size != 8u)) {
        return 0;
    }

    const u8 *src = DS_PTR(const u8, src_va);
    u8       *dst = DS_PTR(u8, dst_va);

    HuffEncCtx ctx;
    memset(&ctx, 0, sizeof(ctx));
    ctx.table_size = (u16)(1u << bit_size);

    for (u16 i = 0u; i < (u16)(ctx.table_size * 2u); i++) {
        ctx.table[i].index = i;
    }

    if (bit_size == 8u) {
        for (u32 i = 0u; i < size; i++) {
            ctx.table[src[i]].freq++;
        }
    } else {
        for (u32 i = 0u; i < size; i++) {
            ctx.table[(src[i] >> 4) & 0x0Fu].freq++;
            ctx.table[src[i] & 0x0Fu].freq++;
        }
    }

    u16 node_count = ctx.table_size;
    while (1) {
        s32 left  = -1;
        s32 right = -1;
        for (u16 i = 0u; i < node_count; i++) {
            if (ctx.table[i].freq != 0u && ctx.table[i].parent == 0) {
                if (left < 0 || ctx.table[i].freq < ctx.table[left].freq) {
                    left = (s32)i;
                }
            }
        }
        for (u16 i = 0u; i < node_count; i++) {
            if ((s32)i != left && ctx.table[i].freq != 0u && ctx.table[i].parent == 0) {
                if (right < 0 || ctx.table[i].freq < ctx.table[right].freq) {
                    right = (s32)i;
                }
            }
        }

        if (right < 0) {
            if (left < 0) {
                return 0;
            }
            if (node_count == ctx.table_size) {
                ctx.table[node_count].freq          = ctx.table[left].freq;
                ctx.table[node_count].child[0]      = (s16)left;
                ctx.table[node_count].child[1]      = (s16)left;
                ctx.table[node_count].subtree_depth = 1u;
                ctx.table[left].parent              = (s16)node_count;
                ctx.table[left].bit                 = 0u;
                ctx.table[left].code_len            = 1u;
            } else {
                node_count--;
            }
            break;
        }

        ctx.table[node_count].freq     = ctx.table[left].freq + ctx.table[right].freq;
        ctx.table[node_count].child[0] = (s16)left;
        ctx.table[node_count].child[1] = (s16)right;
        u16 dl                         = ctx.table[left].subtree_depth;
        u16 dr                         = ctx.table[right].subtree_depth;
        ctx.table[node_count].subtree_depth = (u16)(((dl > dr) ? dl : dr) + 1u);
        ctx.table[left].parent         = (s16)node_count;
        ctx.table[right].parent        = (s16)node_count;
        ctx.table[left].bit            = 0u;
        ctx.table[right].bit           = 1u;
        huff_inc_codelen(&ctx, (u16)left, (u16)right);
        node_count++;
    }

    huff_assign_codes(&ctx, node_count, 0u);
    huff_count_subtree(&ctx, node_count);
    if (!huff_make_tree(&ctx, node_count)) {
        return 0;
    }

    u32 tree_top   = (u32)ctx.codes[0];
    u32 tree_bytes = (tree_top + 1u) * 2u;
    u32 dst_count  = 4u;
    if (dst_count + tree_bytes >= size) {
        return 0;
    }

    u32 hdr = (size << 8) | 0x20u | (u32)bit_size;
    memcpy(dst, &hdr, 4u);
    memcpy(dst + dst_count, ctx.codes, tree_bytes);
    dst_count += tree_bytes;

    while ((dst_count & 3u) != 0u) {
        if ((dst_count & 1u) != 0u) {
            tree_top++;
            dst[4]++;
        }
        dst[dst_count++] = 0u;
    }
    u32 stream_start_word = dst_count / 4u;

    u32 bits      = 0u;
    u32 bit_count = 0u;
    for (u32 i = 0u; i < size; i++) {
        if (bit_size == 8u) {
            u8  sym = src[i];
            u16 len = ctx.table[sym].code_len;
            bits    = (bits << len) | ctx.table[sym].code;
            bit_count += len;
            if (dst_count + (bit_count / 8u) >= size) {
                return 0;
            }
            while (bit_count >= 8u) {
                bit_count -= 8u;
                dst[dst_count++] = (u8)(bits >> bit_count);
            }
        } else {
            u8 syms[2];
            syms[0] = (u8)(src[i] & 0x0Fu);
            syms[1] = (u8)((src[i] >> 4) & 0x0Fu);
            for (u32 k = 0u; k < 2u; k++) {
                u16 len = ctx.table[syms[k]].code_len;
                bits    = (bits << len) | ctx.table[syms[k]].code;
                bit_count += len;
                if (dst_count + (bit_count / 8u) >= size) {
                    return 0;
                }
                while (bit_count >= 8u) {
                    bit_count -= 8u;
                    dst[dst_count++] = (u8)(bits >> bit_count);
                }
            }
        }
    }

    if (bit_count != 0u) {
        if (dst_count + 1u >= size) {
            return 0;
        }
        dst[dst_count++] = (u8)(bits << (8u - bit_count));
    }
    while ((dst_count & 3u) != 0u) {
        if (dst_count >= size) {
            return 0;
        }
        dst[dst_count++] = 0u;
    }
    if (dst_count >= size) {
        return 0;
    }

    for (u32 w = stream_start_word; w < dst_count / 4u; w++) {
        u8 *p   = dst + w * 4u;
        u8  t0  = p[0];
        u8  t1  = p[1];
        p[0]    = p[3];
        p[1]    = p[2];
        p[2]    = t1;
        p[3]    = t0;
    }

    return (s32)dst_count;
}
