/*
 * lsw2-native: Pure C11 NitroSystem GFD / G3D & Joint Animation HLE.
 *
 * Verified against USA ARM9 objects (0x020c2b84..0x020c7b5c) and ../lsw2-cpp/src/.
 * Completely decoupled from lsw2game.
 */
#include "ds_compat.h"
#include "game_protos.h"
#include "ds_gx.h"
#include "ds_os.h"

/* --------------------------------------------------------------------------
 * GE Buffer & Global State Helpers (Self-Contained, Decoupled from lsw2game)
 * -------------------------------------------------------------------------- */

enum {
    GE_BUF_OFS_IDX  = 0x00u,
    GE_BUF_OFS_DATA = 0x04u,
    GE_BUF_CAPACITY = 0xC0u
};

void ds_g3d_ge_flush_buffer(void) {
    DS_GLOBAL(s32, data_027e0e78) = 0;

    ds_ptr buf = DS_GLOBAL(ds_ptr, NNS_G3dGeBuffer);
    if (buf != 0u) {
        u32 count = DS_FIELD_R(u32, buf, GE_BUF_OFS_IDX);
        if (count != 0u) {
            MIi_CpuSend32(buf + GE_BUF_OFS_DATA, DS_REG_GXFIFO, count << 2);
            DS_FIELD_W(u32, buf, GE_BUF_OFS_IDX, 0u);
        }
    }
}

void ds_g3d_ge_buffer_op_n(u32 op, ds_ptr args, u32 num) {
    if (DS_GLOBAL(s32, data_027e0e78) != 0) {
        ds_ptr buf = DS_GLOBAL(ds_ptr, NNS_G3dGeBuffer);
        if (buf != 0u) {
            u32 old_idx  = DS_FIELD_R(u32, buf, GE_BUF_OFS_IDX);
            u32 next_idx = old_idx + 1u;
            if (next_idx + num <= GE_BUF_CAPACITY) {
                DS_FIELD_W(u32, buf, GE_BUF_OFS_IDX, next_idx);
                DS_FIELD_W(u32, buf, GE_BUF_OFS_DATA + (old_idx << 2), op);
                if (num == 0u) {
                    return;
                }
                u32 cur_idx = DS_FIELD_R(u32, buf, GE_BUF_OFS_IDX);
                func_020cf27c(args, buf + GE_BUF_OFS_DATA + (cur_idx << 2), num << 2);
                DS_FIELD_W(u32, buf, GE_BUF_OFS_IDX, DS_FIELD_R(u32, buf, GE_BUF_OFS_IDX) + num);
                return;
            }
        }
    }

    ds_ptr buf = DS_GLOBAL(ds_ptr, NNS_G3dGeBuffer);
    if (buf != 0u && DS_FIELD_R(u32, buf, GE_BUF_OFS_IDX) != 0u) {
        ds_g3d_ge_flush_buffer();
    } else if (DS_GLOBAL(s32, data_027e0e78) != 0) {
        DS_GLOBAL(s32, data_027e0e78) = 0;
    }

    DS_MMIO_W32(DS_REG_GXFIFO, op);
    if (num != 0u) {
        MIi_CpuSend32(args, DS_REG_GXFIFO, num << 2);
    }
}

void ds_g3d_glb_flush_vp(void) {
    ds_ptr mark   = ds_stack_mark();
    ds_ptr mode_p = ds_stack_alloc(4u);

    ds_g3d_ge_buffer_op_n(0x1610u, DS_ADDR(data_027e0c18), 0x11u);
    ds_g3d_ge_buffer_op_n(0x19u, DS_ADDR(data_027e0c60), 0x0Cu);
    *DS_PTR(s32, mode_p) = 2;
    ds_g3d_ge_buffer_op_n(0x10u, mode_p, 1u);
    ds_g3d_ge_buffer_op_n(0x15u, DS_ADDR(data_027e0c90), 0x20u);

    ds_ptr glb = DS_ADDR(NNS_G3dGlb);
    u32    fc  = DS_FIELD_R(u32, glb, 0xFCu);
    DS_FIELD_W(u32, glb, 0xFCu, (fc & ~1u) | 2u);
    ds_stack_restore(mark);
}

/* --------------------------------------------------------------------------
 * NitroSystem GFD — VRAM Transfer Manager
 * -------------------------------------------------------------------------- */

/* s_VramTransferManager (0x02112614) offsets */
enum {
    VTM_ARR       = 0x00u,
    VTM_LEN       = 0x04u,
    VTM_IDX_FRONT = 0x08u,
    VTM_IDX_REAR  = 0x0Au,
    VTM_NUM_TASKS = 0x0Cu,
    VTM_TOTAL_SZ  = 0x10u
};

/* Task (16 bytes) offsets */
enum {
    VTK_TYPE      = 0x00u,
    VTK_PSRC      = 0x04u,
    VTK_DST_ADDR  = 0x08u,
    VTK_SZ_BYTE   = 0x0Cu,
    VTK_SIZE      = 0x10u
};

void NNS_GfdInitVramTransferManager(s32 p_task_array, s32 length) {
    ds_ptr mgr = DS_ADDR(s_VramTransferManager);
    DS_FIELD_W(s32, mgr, VTM_ARR, p_task_array);
    DS_FIELD_W(s32, mgr, VTM_LEN, length);
    DS_FIELD_W(u16, mgr, VTM_IDX_REAR, 0u);
    DS_FIELD_W(u16, mgr, VTM_IDX_FRONT, 0u);
    DS_FIELD_W(u16, mgr, VTM_NUM_TASKS, 0u);
    DS_FIELD_W(u32, mgr, VTM_TOTAL_SZ, 0u);
}

s32 NNS_GfdRegisterNewVramTransferTask(s32 type, s32 dst_addr, s32 p_src, s32 sz_byte) {
    ds_ptr mgr = DS_ADDR(s_VramTransferManager);
    u32    len = DS_FIELD_R(u32, mgr, VTM_LEN);
    u16    num = DS_FIELD_R(u16, mgr, VTM_NUM_TASKS);

    if (len != 0u && (u32)num == len) {
        if ((DS_MMIO_R32(DS_REG_IME) & 1u) != 0u &&
            (DS_MMIO_R32(DS_REG_IE) & 1u) != 0u &&
            DS_PTR(ds_ptr, DS_ADDR(OS_IRQTable))[0] != 0u) {
            NNS_GfdDoVramTransfer();
            num = DS_FIELD_R(u16, mgr, VTM_NUM_TASKS);
        }
    }
    if (len == 0u || (u32)num == len) {
        return 0;
    }

    u16    rear = DS_FIELD_R(u16, mgr, VTM_IDX_REAR);
    ds_ptr arr  = DS_FIELD_R(ds_ptr, mgr, VTM_ARR);
    ds_ptr task = arr + (u32)rear * VTK_SIZE;

    DS_FIELD_W(s32, task, VTK_TYPE, type);
    DS_FIELD_W(s32, task, VTK_PSRC, p_src);
    DS_FIELD_W(s32, task, VTK_DST_ADDR, dst_addr);
    DS_FIELD_W(s32, task, VTK_SZ_BYTE, sz_byte);

    DS_FIELD_W(u16, mgr, VTM_IDX_REAR, (u16)(((u32)rear + 1u) % len));
    DS_FIELD_W(u16, mgr, VTM_NUM_TASKS, (u16)(num + 1u));
    DS_FIELD_W(u32, mgr, VTM_TOTAL_SZ, DS_FIELD_R(u32, mgr, VTM_TOTAL_SZ) + (u32)sz_byte);
    ds_os_advance_clock(2000u);
    return 1;
}

void NNS_GfdDoVramTransfer(void) {
    ds_ptr mgr = DS_ADDR(s_VramTransferManager);
    u32    len = DS_FIELD_R(u32, mgr, VTM_LEN);
    if (len == 0u) {
        return;
    }

    while (DS_FIELD_R(u16, mgr, VTM_NUM_TASKS) != 0u) {
        u16    front    = DS_FIELD_R(u16, mgr, VTM_IDX_FRONT);
        ds_ptr arr      = DS_FIELD_R(ds_ptr, mgr, VTM_ARR);
        ds_ptr task     = arr + (u32)front * VTK_SIZE;
        u32    type     = DS_FIELD_R(u32, task, VTK_TYPE);
        ds_ptr p_src    = DS_FIELD_R(ds_ptr, task, VTK_PSRC);
        u32    dst_addr = DS_FIELD_R(u32, task, VTK_DST_ADDR);
        u32    sz_byte  = DS_FIELD_R(u32, task, VTK_SZ_BYTE);

        DS_FIELD_W(u16, mgr, VTM_IDX_FRONT, (u16)(((u32)front + 1u) % len));
        DS_FIELD_W(u16, mgr, VTM_NUM_TASKS, (u16)(DS_FIELD_R(u16, mgr, VTM_NUM_TASKS) - 1u));

        DC_FlushRange((s32)p_src, (s32)sz_byte);
        ds_gx_vram_transfer(type, p_src, dst_addr, sz_byte);

        DS_FIELD_W(u32, mgr, VTM_TOTAL_SZ, DS_FIELD_R(u32, mgr, VTM_TOTAL_SZ) - sz_byte);
    }
}

/* --------------------------------------------------------------------------
 * NitroSystem GFD — Linked Texture & Palette VRAM Managers
 * -------------------------------------------------------------------------- */

/* GfdVramBlock (16 bytes) offsets */
enum {
    GFD_BLK_OFF  = 0x00u,
    GFD_BLK_SZ   = 0x04u,
    GFD_BLK_PREV = 0x08u,
    GFD_BLK_NEXT = 0x0Cu,
    GFD_BLK_SIZE = 0x10u
};

/* mgr_ (0x02112628) offsets */
enum {
    MGR_TEX_FREE_NRM  = 0x00u,
    MGR_TEX_FREE_4X4  = 0x04u,
    MGR_TEX_NODE_POOL = 0x08u,
    MGR_TEX_SZ_BYTE   = 0x0Cu,
    MGR_TEX_SZ_4X4    = 0x10u,
    MGR_TEX_WORK      = 0x14u,
    MGR_TEX_WORK_SZ   = 0x18u
};

/* data_02112644 offsets */
enum {
    MGR_PLTT_FREE      = 0x00u,
    MGR_PLTT_NODE_POOL = 0x04u,
    MGR_PLTT_SZ_BYTE   = 0x08u,
    MGR_PLTT_WORK      = 0x0Cu,
    MGR_PLTT_WORK_SZ   = 0x10u
};

static ds_ptr gfd_init_block_pool(ds_ptr pool_va, u32 count) {
    if (pool_va == 0u || count == 0u) {
        return 0u;
    }
    for (u32 i = 0u; i + 1u < count; i++) {
        ds_ptr cur  = pool_va + i * GFD_BLK_SIZE;
        ds_ptr next = pool_va + (i + 1u) * GFD_BLK_SIZE;
        DS_FIELD_W(ds_ptr, cur, GFD_BLK_NEXT, next);
        DS_FIELD_W(ds_ptr, next, GFD_BLK_PREV, cur);
    }
    DS_FIELD_W(ds_ptr, pool_va, GFD_BLK_PREV, 0u);
    DS_FIELD_W(ds_ptr, pool_va + (count - 1u) * GFD_BLK_SIZE, GFD_BLK_NEXT, 0u);
    return pool_va;
}

static s32 gfd_add_new_free_block(ds_ptr freepool_va, ds_ptr nodepool_va, u32 off, u32 sz) {
    ds_ptr node = *DS_PTR(ds_ptr, nodepool_va);
    if (node == 0u) {
        return 0;
    }
    *DS_PTR(ds_ptr, nodepool_va) = DS_FIELD_R(ds_ptr, node, GFD_BLK_NEXT);

    DS_FIELD_W(u32, node, GFD_BLK_OFF, off);
    DS_FIELD_W(u32, node, GFD_BLK_SZ, sz);
    DS_FIELD_W(ds_ptr, node, GFD_BLK_PREV, 0u);

    ds_ptr head = *DS_PTR(ds_ptr, freepool_va);
    if (head != 0u) {
        DS_FIELD_W(ds_ptr, head, GFD_BLK_PREV, node);
    }
    DS_FIELD_W(ds_ptr, node, GFD_BLK_NEXT, head);
    *DS_PTR(ds_ptr, freepool_va) = node;
    return 1;
}

static s32 gfd_alloc_lnk_vram_aligned(ds_ptr freepool_va, ds_ptr nodepool_va, u32 *out_off, u32 size, u32 align) {
    ds_ptr blk    = *DS_PTR(ds_ptr, freepool_va);
    ds_ptr best   = 0u;
    u32    outoff = 0u;
    u32    need   = 0u;
    u32    pad    = 0u;
    u32    a1     = align - 1u;
    u32    mask   = ~a1;

    while (blk != 0u) {
        u32 blk_off = DS_FIELD_R(u32, blk, GFD_BLK_OFF);
        u32 blk_sz  = DS_FIELD_R(u32, blk, GFD_BLK_SZ);
        if (align > 1u) {
            outoff = (blk_off + a1) & mask;
            pad    = outoff - blk_off;
            need   = size + pad;
        } else {
            outoff = blk_off;
            pad    = 0u;
            need   = size;
        }
        if (blk_sz >= need) {
            best = blk;
            break;
        }
        blk = DS_FIELD_R(ds_ptr, blk, GFD_BLK_NEXT);
    }

    if (best == 0u) {
        *out_off = 0u;
        return 0;
    }

    if (pad != 0u) {
        ds_ptr nb = *DS_PTR(ds_ptr, nodepool_va);
        if (nb == 0u) {
            *out_off = 0u;
            return 0;
        }
        *DS_PTR(ds_ptr, nodepool_va) = DS_FIELD_R(ds_ptr, nb, GFD_BLK_NEXT);
        DS_FIELD_W(u32, nb, GFD_BLK_OFF, DS_FIELD_R(u32, best, GFD_BLK_OFF));
        DS_FIELD_W(u32, nb, GFD_BLK_SZ, pad);
        DS_FIELD_W(ds_ptr, nb, GFD_BLK_PREV, 0u);
        ds_ptr h = *DS_PTR(ds_ptr, freepool_va);
        if (h != 0u) {
            DS_FIELD_W(ds_ptr, h, GFD_BLK_PREV, nb);
        }
        DS_FIELD_W(ds_ptr, nb, GFD_BLK_NEXT, h);
        *DS_PTR(ds_ptr, freepool_va) = nb;
    }

    u32 rem_sz  = DS_FIELD_R(u32, best, GFD_BLK_SZ) - need;
    u32 rem_off = DS_FIELD_R(u32, best, GFD_BLK_OFF) + need;
    DS_FIELD_W(u32, best, GFD_BLK_SZ, rem_sz);
    DS_FIELD_W(u32, best, GFD_BLK_OFF, rem_off);

    if (rem_sz == 0u) {
        ds_ptr n = DS_FIELD_R(ds_ptr, best, GFD_BLK_NEXT);
        ds_ptr p = DS_FIELD_R(ds_ptr, best, GFD_BLK_PREV);
        if (p != 0u) {
            DS_FIELD_W(ds_ptr, p, GFD_BLK_NEXT, n);
        } else {
            *DS_PTR(ds_ptr, freepool_va) = n;
        }
        if (n != 0u) {
            DS_FIELD_W(ds_ptr, n, GFD_BLK_PREV, p);
        }
        ds_ptr sh = *DS_PTR(ds_ptr, nodepool_va);
        if (sh != 0u) {
            DS_FIELD_W(ds_ptr, sh, GFD_BLK_PREV, best);
        }
        DS_FIELD_W(ds_ptr, best, GFD_BLK_NEXT, sh);
        DS_FIELD_W(ds_ptr, best, GFD_BLK_PREV, 0u);
        *DS_PTR(ds_ptr, nodepool_va) = best;
    }

    *out_off = outoff;
    return 1;
}

static s32 gfd_free_lnk_vram(ds_ptr freepool_va, ds_ptr nodepool_va, u32 offset, u32 size) {
    u32    range_start  = offset;
    u32    range_end    = offset + size;
    u32    merged_start = range_start;
    u32    merged_end   = range_end;
    ds_ptr node         = *DS_PTR(ds_ptr, freepool_va);

    while (node != 0u) {
        ds_ptr next = DS_FIELD_R(ds_ptr, node, GFD_BLK_NEXT);
        u32    off  = DS_FIELD_R(u32, node, GFD_BLK_OFF);
        u32    sz   = DS_FIELD_R(u32, node, GFD_BLK_SZ);

        if (off == range_end) {
            ds_ptr p = DS_FIELD_R(ds_ptr, node, GFD_BLK_PREV);
            merged_end = off + sz;
            if (p != 0u) {
                DS_FIELD_W(ds_ptr, p, GFD_BLK_NEXT, next);
            } else {
                *DS_PTR(ds_ptr, freepool_va) = next;
            }
            if (next != 0u) {
                DS_FIELD_W(ds_ptr, next, GFD_BLK_PREV, p);
            }
            ds_ptr np = *DS_PTR(ds_ptr, nodepool_va);
            if (np != 0u) {
                DS_FIELD_W(ds_ptr, np, GFD_BLK_PREV, node);
            }
            DS_FIELD_W(ds_ptr, node, GFD_BLK_NEXT, np);
            DS_FIELD_W(ds_ptr, node, GFD_BLK_PREV, 0u);
            *DS_PTR(ds_ptr, nodepool_va) = node;
        } else if (off + sz == range_start) {
            ds_ptr p = DS_FIELD_R(ds_ptr, node, GFD_BLK_PREV);
            ds_ptr n = DS_FIELD_R(ds_ptr, node, GFD_BLK_NEXT);
            merged_start = off;
            if (p != 0u) {
                DS_FIELD_W(ds_ptr, p, GFD_BLK_NEXT, n);
            } else {
                *DS_PTR(ds_ptr, freepool_va) = n;
            }
            if (n != 0u) {
                DS_FIELD_W(ds_ptr, n, GFD_BLK_PREV, p);
            }
            ds_ptr np = *DS_PTR(ds_ptr, nodepool_va);
            if (np != 0u) {
                DS_FIELD_W(ds_ptr, np, GFD_BLK_PREV, node);
            }
            DS_FIELD_W(ds_ptr, node, GFD_BLK_NEXT, np);
            DS_FIELD_W(ds_ptr, node, GFD_BLK_PREV, 0u);
            *DS_PTR(ds_ptr, nodepool_va) = node;
        }
        node = next;
    }

    return gfd_add_new_free_block(freepool_va, nodepool_va, merged_start, merged_end - merged_start);
}

static void gfd_reset_lnk_tex_vram_state(void) {
    struct {
        u32 free_sz;
        u32 nrm_sz;
        u32 comp_sz;
    } slots[4];

    for (u32 i = 0u; i < 4u; i++) {
        slots[i].free_sz = 0x20000u;
        slots[i].nrm_sz  = 0u;
        slots[i].comp_sz = 0u;
    }

    ds_ptr mgr      = DS_ADDR(mgr_);
    u32    sz_byte  = DS_FIELD_R(u32, mgr, MGR_TEX_SZ_BYTE);
    u32    sz_4x4   = DS_FIELD_R(u32, mgr, MGR_TEX_SZ_4X4);
    u32    idx_sz   = sz_4x4 >> 1;
    u32    nrm_rem  = sz_byte - (sz_4x4 + idx_sz);
    u32    comp_rem = sz_4x4;

    for (u32 i = 0u; i < 4u; i++) {
        if (i == 0u || i == 2u) {
            if (slots[i].free_sz != 0u && comp_rem != 0u) {
                u32 take = (slots[i].free_sz > comp_rem) ? comp_rem : slots[i].free_sz;
                slots[i].comp_sz += take;
                comp_rem -= take;
                slots[i].free_sz -= take;
            }
        }
    }

    slots[1].free_sz -= idx_sz;

    for (u32 i = 0u; i < 4u; i++) {
        if (slots[i].free_sz != 0u && nrm_rem != 0u) {
            u32 take = (slots[i].free_sz > nrm_rem) ? nrm_rem : slots[i].free_sz;
            slots[i].nrm_sz += take;
            nrm_rem -= take;
            slots[i].free_sz -= take;
        }
    }

    ds_ptr nrm_head  = mgr + MGR_TEX_FREE_NRM;
    ds_ptr comp_head = mgr + MGR_TEX_FREE_4X4;
    ds_ptr pool_head = mgr + MGR_TEX_NODE_POOL;
    *DS_PTR(ds_ptr, nrm_head)  = 0u;
    *DS_PTR(ds_ptr, comp_head) = 0u;

    ds_ptr work    = DS_FIELD_R(ds_ptr, mgr, MGR_TEX_WORK);
    u32    work_sz = DS_FIELD_R(u32, mgr, MGR_TEX_WORK_SZ);
    *DS_PTR(ds_ptr, pool_head) = gfd_init_block_pool(work, work_sz >> 4);

    if (slots[0].comp_sz != 0u) {
        gfd_add_new_free_block(comp_head, pool_head, 0u, slots[0].comp_sz);
    }
    if (slots[0].nrm_sz != 0u) {
        gfd_add_new_free_block(nrm_head, pool_head, slots[0].comp_sz, slots[0].nrm_sz);
    }
    if (slots[2].comp_sz != 0u) {
        gfd_add_new_free_block(comp_head, pool_head, 0x40000u, slots[2].comp_sz);
    }
    if (slots[2].nrm_sz != 0u) {
        gfd_add_new_free_block(nrm_head, pool_head, 0x40000u + slots[2].comp_sz, slots[2].nrm_sz);
    }
    if (slots[3].nrm_sz != 0u) {
        gfd_add_new_free_block(nrm_head, pool_head, 0x60000u, slots[3].nrm_sz);
    }
    if (slots[1].nrm_sz != 0u) {
        gfd_add_new_free_block(nrm_head, pool_head, idx_sz + 0x20000u, slots[1].nrm_sz);
    }
}

static void gfd_reset_lnk_pltt_vram_state(void) {
    ds_ptr pltt = DS_ADDR(data_02112644);
    ds_ptr head = pltt + MGR_PLTT_FREE;
    ds_ptr pool = pltt + MGR_PLTT_NODE_POOL;
    ds_ptr work = DS_FIELD_R(ds_ptr, pltt, MGR_PLTT_WORK);
    u32    wsz  = DS_FIELD_R(u32, pltt, MGR_PLTT_WORK_SZ);
    u32    sz   = DS_FIELD_R(u32, pltt, MGR_PLTT_SZ_BYTE);

    *DS_PTR(ds_ptr, pool) = gfd_init_block_pool(work, wsz >> 4);
    *DS_PTR(ds_ptr, head) = 0u;
    gfd_add_new_free_block(head, pool, 0u, sz);
}

s32 ds_gfd_default_err_alloc_tex(s32 sz, s32 is4x4, s32 opt) {
    DS_UNUSED(sz);
    DS_UNUSED(is4x4);
    DS_UNUSED(opt);
    return 0;
}

s32 ds_gfd_default_err_free_tex(s32 key) {
    DS_UNUSED(key);
    return -1;
}

s32 ds_gfd_default_err_alloc_pltt(s32 sz, s32 is4pltt, s32 opt) {
    DS_UNUSED(sz);
    DS_UNUSED(is4pltt);
    DS_UNUSED(opt);
    return 0;
}

s32 ds_gfd_default_err_free_pltt(s32 key) {
    DS_UNUSED(key);
    return -1;
}

s32 ds_gfd_alloc_lnk_tex_vram(s32 sz, s32 is4x4, s32 opt) {
    DS_UNUSED(opt);
    u32 aligned_sz = (sz == 0) ? 0x10u : (((u32)sz + 0xFu) & ~0xFu);
    if (aligned_sz >= 0x7FFF0u) {
        return 0;
    }

    ds_ptr mgr       = DS_ADDR(mgr_);
    ds_ptr freepool  = (is4x4 != 0) ? (mgr + MGR_TEX_FREE_4X4) : (mgr + MGR_TEX_FREE_NRM);
    ds_ptr nodepool  = mgr + MGR_TEX_NODE_POOL;
    u32    out_off   = 0u;

    if (gfd_alloc_lnk_vram_aligned(freepool, nodepool, &out_off, aligned_sz, 0u) == 0) {
        return 0;
    }

    u32 key = ((aligned_sz >> 4) << 16) | ((out_off >> 3) & 0xFFFFu) | ((is4x4 != 0) ? 0x80000000u : 0u);
    return (s32)key;
}

s32 ds_gfd_free_lnk_tex_vram(s32 key) {
    u32 ukey = (u32)key;
    u32 off  = (ukey & 0xFFFFu) << 3;
    u32 size = ((ukey & 0x7FFF0000u) >> 16) << 4;
    u32 flag = (ukey >> 31) & 1u;

    if (size == 0u) {
        return 2;
    }

    ds_ptr mgr      = DS_ADDR(mgr_);
    ds_ptr freepool = (flag != 0u) ? (mgr + MGR_TEX_FREE_4X4) : (mgr + MGR_TEX_FREE_NRM);
    ds_ptr nodepool = mgr + MGR_TEX_NODE_POOL;
    return (gfd_free_lnk_vram(freepool, nodepool, off, size) != 0) ? 0 : 1;
}

s32 ds_gfd_alloc_lnk_pltt_vram(s32 sz, s32 is4pltt, s32 opt) {
    DS_UNUSED(opt);
    u32 aligned_sz = (sz == 0) ? 8u : (((u32)sz + 7u) & ~7u);
    if (aligned_sz >= 0x7FFF8u) {
        return 0;
    }

    ds_ptr pltt     = DS_ADDR(data_02112644);
    ds_ptr freepool = pltt + MGR_PLTT_FREE;
    ds_ptr nodepool = pltt + MGR_PLTT_NODE_POOL;
    u32    out_off  = 0u;
    s32    ok;

    if (is4pltt != 0) {
        ok = gfd_alloc_lnk_vram_aligned(freepool, nodepool, &out_off, aligned_sz, 8u);
        if (ok != 0 && out_off + aligned_sz > 0x10000u) {
            gfd_free_lnk_vram(freepool, nodepool, out_off, aligned_sz);
            return 0;
        }
    } else {
        ok = gfd_alloc_lnk_vram_aligned(freepool, nodepool, &out_off, aligned_sz, 0x10u);
    }

    if (ok == 0) {
        return 0;
    }

    u32 key = ((aligned_sz >> 3) << 16) | ((out_off >> 3) & 0xFFFFu);
    return (s32)key;
}

s32 ds_gfd_free_lnk_pltt_vram(s32 key) {
    u32    ukey     = (u32)key;
    u32    off      = (ukey & 0xFFFFu) << 3;
    u32    size     = (ukey >> 16) * 8u;
    ds_ptr pltt     = DS_ADDR(data_02112644);
    ds_ptr freepool = pltt + MGR_PLTT_FREE;
    ds_ptr nodepool = pltt + MGR_PLTT_NODE_POOL;

    return (gfd_free_lnk_vram(freepool, nodepool, off, size) == 0) ? 1 : 0;
}

static s32 gfd_trampoline_alloc_tex(s32 sz, s32 is4x4, s32 opt) {
    ds_ptr fn = DS_GLOBAL(ds_ptr, NNS_GfdDefaultFuncAllocTexVram);
    if (fn != 0u) {
        return DS_ICALL(fn, s32 (*)(s32, s32, s32), sz, is4x4, opt);
    }
    return ds_gfd_default_err_alloc_tex(sz, is4x4, opt);
}

static s32 gfd_trampoline_free_tex(s32 key) {
    ds_ptr fn = DS_GLOBAL(ds_ptr, NNS_GfdDefaultFuncFreeTexVram);
    if (fn != 0u) {
        return DS_ICALL(fn, s32 (*)(s32), key);
    }
    return ds_gfd_default_err_free_tex(key);
}

static s32 gfd_trampoline_alloc_pltt(s32 sz, s32 is4pltt, s32 opt) {
    ds_ptr fn = DS_GLOBAL(ds_ptr, NNS_GfdDefaultFuncAllocPlttVram);
    if (fn != 0u) {
        return DS_ICALL(fn, s32 (*)(s32, s32, s32), sz, is4pltt, opt);
    }
    return ds_gfd_default_err_alloc_pltt(sz, is4pltt, opt);
}

static s32 gfd_trampoline_free_pltt(s32 key) {
    ds_ptr fn = DS_GLOBAL(ds_ptr, NNS_GfdDefaultFuncFreePlttVram);
    if (fn != 0u) {
        return DS_ICALL(fn, s32 (*)(s32), key);
    }
    return ds_gfd_default_err_free_pltt(key);
}

s32 (*NNS_GfdDefaultFuncAllocTexVram)(s32, s32, s32)  = gfd_trampoline_alloc_tex;
s32 (*NNS_GfdDefaultFuncFreeTexVram)(s32)            = gfd_trampoline_free_tex;
s32 (*NNS_GfdDefaultFuncAllocPlttVram)(s32, s32, s32) = gfd_trampoline_alloc_pltt;
s32 (*NNS_GfdDefaultFuncFreePlttVram)(s32)           = gfd_trampoline_free_pltt;

void NNS_GfdInitLnkTexVramManager(s32 sz_byte, s32 sz_4x4, s32 p_work, s32 sz_work, s32 use_default) {
    ds_ptr mgr = DS_ADDR(mgr_);
    DS_FIELD_W(s32, mgr, MGR_TEX_SZ_BYTE, sz_byte);
    DS_FIELD_W(s32, mgr, MGR_TEX_SZ_4X4, sz_4x4);
    DS_FIELD_W(s32, mgr, MGR_TEX_WORK, p_work);
    DS_FIELD_W(s32, mgr, MGR_TEX_WORK_SZ, sz_work);
    gfd_reset_lnk_tex_vram_state();
    if (use_default != 0) {
        DS_GLOBAL(ds_ptr, NNS_GfdDefaultFuncAllocTexVram) = DS_ADDR(NNS_GfdAllocLnkTexVram);
        DS_GLOBAL(ds_ptr, NNS_GfdDefaultFuncFreeTexVram)  = DS_ADDR(NNS_GfdFreeLnkTexVram);
    }
}

void NNS_GfdInitLnkPlttVramManager(s32 sz_byte, s32 p_work, s32 sz_work, s32 use_default) {
    ds_ptr pltt = DS_ADDR(data_02112644);
    DS_FIELD_W(s32, pltt, MGR_PLTT_SZ_BYTE, sz_byte);
    DS_FIELD_W(s32, pltt, MGR_PLTT_WORK, p_work);
    DS_FIELD_W(s32, pltt, MGR_PLTT_WORK_SZ, sz_work);
    gfd_reset_lnk_pltt_vram_state();
    if (use_default != 0) {
        DS_GLOBAL(ds_ptr, NNS_GfdDefaultFuncAllocPlttVram) = DS_ADDR(NNS_GfdAllocLnkPlttVram);
        DS_GLOBAL(ds_ptr, NNS_GfdDefaultFuncFreePlttVram)  = DS_ADDR(NNS_GfdFreeLnkPlttVram);
    }
}

/* --------------------------------------------------------------------------
 * NitroSystem G3D Global State, Projection & Screen-Space Helpers
 * -------------------------------------------------------------------------- */

static void g3d_mtx_identity43(ds_ptr m_va) {
    s32 *m = DS_PTR(s32, m_va);
    for (u32 i = 0u; i < 12u; i++) {
        m[i] = 0;
    }
    m[0] = 0x1000;
    m[4] = 0x1000;
    m[8] = 0x1000;
}

static void g3d_glb_init(void) {
    ds_ptr glb = DS_ADDR(NNS_G3dGlb);
    DS_FIELD_W(u32, glb, 0x00u, 0x17101610u);
    DS_FIELD_W(u32, glb, 0x04u, 0u);
    DS_FIELD_W(u32, glb, 0x48u, 2u);
    DS_FIELD_W(u32, glb, 0x7Cu, 0x32323232u);
    DS_FIELD_W(u32, glb, 0x90u, 0x60293130u);
    DS_FIELD_W(u32, glb, 0xA4u, 0x33333333u);
    DS_FIELD_W(u32, glb, 0xB8u, 0x002A1B19u);
    g3d_mtx_identity43(DS_ADDR(data_027e0c60));
    MTX_Identity44_(DS_ADDR(data_027e0c1c));
    DS_FIELD_W(u32, glb, 0x80u, 0x2D8B62D8u);
    DS_FIELD_W(u32, glb, 0x84u, 0x40000200u);
    DS_FIELD_W(u32, glb, 0x88u, 0x800001FFu);
    DS_FIELD_W(u32, glb, 0x8Cu, 0xC0080000u);
    DS_FIELD_W(u32, glb, 0x94u, 0x4210C210u);
    DS_FIELD_W(u32, glb, 0x98u, 0x4210C210u);
    DS_FIELD_W(u32, glb, 0x9Cu, 0x001F008Fu);
    DS_FIELD_W(u32, glb, 0xA0u, 0xBFFF0000u);
    DS_FIELD_W(u32, glb, 0xA8u, 0x00007FFFu);
    DS_FIELD_W(u32, glb, 0xACu, 0x4000001Fu);
    DS_FIELD_W(u32, glb, 0xB0u, 0x800003E0u);
    DS_FIELD_W(u32, glb, 0xB4u, 0xC0007C00u);
    DS_FIELD_W(u32, glb, 0xE0u, 0u);
    DS_FIELD_W(u32, glb, 0xE4u, 0u);
    DS_FIELD_W(u32, glb, 0xE8u, 0u);
    MTX_Identity33_(DS_ADDR(data_027e0cd0));
    DS_FIELD_W(s32, glb, 0xECu, 0x1000);
    DS_FIELD_W(s32, glb, 0xF0u, 0x1000);
    DS_FIELD_W(s32, glb, 0xF4u, 0x1000);
    DS_FIELD_W(s32, glb, 0xF8u, 0);
    DS_FIELD_W(u32, glb, 0xFCu, 0u);
    DS_FIELD_W(s32, glb, 0x248u, 0);
    DS_FIELD_W(s32, glb, 0x244u, 0);
    DS_FIELD_W(s32, glb, 0x240u, 0);
    DS_FIELD_W(s32, glb, 0x254u, 0);
    DS_FIELD_W(s32, glb, 0x24Cu, 0);
    DS_FIELD_W(s32, glb, 0x250u, 0x1000);
    DS_FIELD_W(s32, glb, 0x25Cu, 0);
    DS_FIELD_W(s32, glb, 0x258u, 0);
    DS_FIELD_W(s32, glb, 0x260u, -0x1000);
}

void NNS_G3dInit(void) {
    ds_g3x_init();
    g3d_glb_init();
    u32 stat = DS_MMIO_R32(DS_REG_GXSTAT);
    DS_MMIO_W32(DS_REG_GXSTAT, (stat & ~0xC0000000u) | 0x80000000u);
}

void NNS_G3dGeSetBuffer(ds_ptr buf_va) {
    if (DS_GLOBAL(ds_ptr, NNS_G3dGeBuffer) == 0u) {
        *DS_PTR(s32, buf_va)               = 0;
        DS_GLOBAL(ds_ptr, NNS_G3dGeBuffer) = buf_va;
    }
}

void func_020c5dec(s32 flag) {
    DS_FIELD_W(s32, DS_ADDR(NNS_G3dGeBuffer), 4u, flag);
}

void NNS_G3dGeSendDL(ds_ptr dl_va, u32 byte_size) {
    if (byte_size < 0x100u || DS_GLOBAL(s32, GXi_DmaId) == -1) {
        if (byte_size >= 4u) {
            ds_g3d_ge_buffer_op_n(*DS_PTR(const u32, dl_va), dl_va + 4u, (byte_size >> 2) - 1u);
        }
        return;
    }
    ds_g3d_ge_flush_buffer();
    DS_GLOBAL(s32, data_027e0e78) = 1;
    MIi_CpuSend32(dl_va, DS_REG_GXFIFO, byte_size);
    DS_GLOBAL(s32, data_027e0e78) = 0;
}

void func_020c4234(void) {
    ds_g3d_ge_buffer_op_n(DS_GLOBAL(u32, NNS_G3dGlb), DS_ADDR(NNS_G3dGlb) + 4u, 0x3Eu);
    ds_ptr glb = DS_ADDR(NNS_G3dGlb);
    u32    fc  = DS_FIELD_R(u32, glb, 0xFCu);
    DS_FIELD_W(u32, glb, 0xFCu, fc & ~3u);
}

void func_020c42dc(ds_ptr vec_va) {
    const s32 *src = DS_PTR(const s32, vec_va);
    s32       *dst = DS_PTR(s32, DS_ADDR(data_027e0cf4));
    dst[0]         = src[0];
    dst[1]         = src[1];
    dst[2]         = src[2];
    ds_ptr glb     = DS_ADDR(NNS_G3dGlb);
    DS_FIELD_W(u32, glb, 0xFCu, DS_FIELD_R(u32, glb, 0xFCu) & ~0xA4u);
}

void func_020c4304(ds_ptr vec_va) {
    const s32 *src = DS_PTR(const s32, vec_va);
    s32       *dst = DS_PTR(s32, DS_ADDR(data_027e0d00));
    dst[0]         = src[0];
    dst[1]         = src[1];
    dst[2]         = src[2];
    ds_ptr glb     = DS_ADDR(NNS_G3dGlb);
    DS_FIELD_W(u32, glb, 0xFCu, DS_FIELD_R(u32, glb, 0xFCu) & ~0xA4u);
}

void NNS_G3dGlbMaterialColorDiffAmb(s32 diffuse, s32 ambient, s32 set_vtx_color) {
    u32 v = (u32)diffuse | ((u32)ambient << 16) | ((set_vtx_color != 0) ? 0x8000u : 0u);
    DS_FIELD_W(u32, DS_ADDR(NNS_G3dGlb), 0x94u, v);
}

void NNS_G3dGlbMaterialColorSpecEmi(s32 specular, s32 emission, s32 shininess_en) {
    u32 v = (u32)specular | ((u32)emission << 16) | ((shininess_en != 0) ? 0x8000u : 0u);
    DS_FIELD_W(u32, DS_ADDR(NNS_G3dGlb), 0x98u, v);
}

void NNS_G3dGlbPolygonAttr(s32 light, s32 poly_mode, s32 cull_mode, s32 poly_id, s32 alpha, s32 misc) {
    u32 v = (u32)misc | (u32)light | ((u32)poly_mode << 4) | ((u32)cull_mode << 6) |
            ((u32)poly_id << 24) | ((u32)alpha << 16);
    DS_FIELD_W(u32, DS_ADDR(NNS_G3dGlb), 0x9Cu, v);
}

static s32 g3d_mtx_inverse43(ds_ptr src_va, ds_ptr dst_va) {
    const s32 *s = DS_PTR(const s32, src_va);
    s32        tmp[12];

    s32 det0 = (s32)(((s64)s[4] * s[8] - (s64)s[5] * s[7] + 0x800) >> 12);
    s32 det1 = (s32)(((s64)s[3] * s[8] - (s64)s[5] * s[6] + 0x800) >> 12);
    s32 det2 = (s32)(((s64)s[3] * s[7] - (s64)s[4] * s[6] + 0x800) >> 12);
    s32 det  = (s32)(((s64)s[0] * det0 - (s64)s[1] * det1 + (s64)s[2] * det2 + 0x800) >> 12);

    if (det == 0) {
        return -1;
    }

    FX_DivAsync(0x1000, det);
    s32 t01 = (s32)(((s64)s[1] * s[8] - (s64)s[7] * s[2]) >> 12);
    s32 t02 = (s32)(((s64)s[1] * s[5] - (s64)s[4] * s[2]) >> 12);
    s32 t11 = (s32)(((s64)s[0] * s[8] - (s64)s[6] * s[2]) >> 12);
    s32 t12 = (s32)(((s64)s[0] * s[5] - (s64)s[3] * s[2]) >> 12);
    s32 inv = func_020c930c();

    tmp[0] = (s32)(((s64)inv * det0) >> 12);
    tmp[1] = -(s32)(((s64)inv * t01) >> 12);
    tmp[2] = (s32)(((s64)inv * t02) >> 12);

    tmp[3] = -(s32)(((s64)inv * det1) >> 12);
    tmp[4] = (s32)(((s64)inv * t11) >> 12);
    tmp[5] = -(s32)(((s64)inv * t12) >> 12);

    tmp[6] = (s32)(((s64)inv * det2) >> 12);
    tmp[7] = -(s32)(((s64)inv * (s32)(((s64)s[0] * s[7] - (s64)s[6] * s[1]) >> 12)) >> 12);
    tmp[8] = (s32)(((s64)inv * (s32)(((s64)s[0] * s[4] - (s64)s[3] * s[1]) >> 12)) >> 12);

    tmp[9]  = -(s32)(((s64)tmp[0] * s[9] + (s64)tmp[3] * s[10] + (s64)tmp[6] * s[11]) >> 12);
    tmp[10] = -(s32)(((s64)tmp[1] * s[9] + (s64)tmp[4] * s[10] + (s64)tmp[7] * s[11]) >> 12);
    tmp[11] = -(s32)(((s64)tmp[2] * s[9] + (s64)tmp[5] * s[10] + (s64)tmp[8] * s[11]) >> 12);

    s32 *d = DS_PTR(s32, dst_va);
    for (u32 i = 0u; i < 12u; i++) {
        d[i] = tmp[i];
    }
    return 0;
}

ds_ptr NNS_G3dGlbGetInvV(void) {
    ds_ptr glb = DS_ADDR(NNS_G3dGlb);
    u32    fc  = DS_FIELD_R(u32, glb, 0xFCu);
    if ((fc & 8u) == 0u) {
        g3d_mtx_inverse43(DS_ADDR(data_027e0c60), DS_ADDR(data_027e0d14));
        DS_FIELD_W(u32, glb, 0xFCu, fc | 8u);
    }
    return DS_ADDR(data_027e0d14);
}

static void g3d_calc_srt_camera_mtx(void) {
    MTX_Concat43(DS_ADDR(data_027e0cd0), DS_ADDR(data_027e0c60), DS_ADDR(data_027e0d44));
    ds_ptr glb = DS_ADDR(NNS_G3dGlb);
    MTX_ScaleApply43(DS_ADDR(data_027e0d44), DS_ADDR(data_027e0d44),
                     DS_FIELD_R(s32, glb, 0xECu), DS_FIELD_R(s32, glb, 0xF0u),
                     DS_FIELD_R(s32, glb, 0xF4u));
    g3d_mtx_inverse43(DS_ADDR(data_027e0d44), DS_ADDR(data_027e0d74));
}

ds_ptr NNS_G3dGlbGetWV(void) {
    ds_ptr glb = DS_ADDR(NNS_G3dGlb);
    u32    fc  = DS_FIELD_R(u32, glb, 0xFCu);
    if ((fc & 0x80u) == 0u) {
        g3d_calc_srt_camera_mtx();
        DS_FIELD_W(u32, glb, 0xFCu, fc | 0x80u);
    }
    return DS_ADDR(data_027e0d44);
}

ds_ptr NNS_G3dGlbGetInvWV(void) {
    ds_ptr glb = DS_ADDR(NNS_G3dGlb);
    u32    fc  = DS_FIELD_R(u32, glb, 0xFCu);
    if ((fc & 0x80u) == 0u) {
        g3d_calc_srt_camera_mtx();
        DS_FIELD_W(u32, glb, 0xFCu, fc | 0x80u);
    }
    return DS_ADDR(data_027e0d74);
}

void NNS_G3dGetCurrentMtx(s32 pos_va, s32 nrm_va) {
    ds_g3d_ge_flush_buffer();
    DS_MMIO_W32(DS_REG_MTX_MODE, 0u);
    DS_MMIO_W32(DS_REG_MTX_PUSH, 0u);
    DS_MMIO_W32(DS_REG_MTX_IDENTITY, 0u);
    if (pos_va != 0) {
        ds_ptr mark = ds_stack_mark();
        ds_ptr sp0  = ds_stack_alloc(64u);
        while (G3X_GetClipMtx(sp0) != 0) {
        }
        MTX_Copy44To43_(sp0, (ds_ptr)pos_va);
        ds_stack_restore(mark);
    }
    if (nrm_va != 0) {
        while (G3X_GetVectorMtx((ds_ptr)nrm_va) != 0) {
        }
    }
    DS_MMIO_W32(DS_REG_MTX_POP, 1u);
    DS_MMIO_W32(DS_REG_MTX_MODE, 2u);
}

static void g3d_inv_async_fx64c(s32 denom) {
    DS_MMIO_W16(DS_REG_DIVCNT, 1u);
    DS_MMIO_W64(DS_REG_DIV_NUMER, (u64)0x1000u << 32);
    DS_MMIO_W64(DS_REG_DIV_DENOM, (u64)(u32)denom);
}

static s64 g3d_wait_fx64c(void) {
    while ((DS_MMIO_R16(DS_REG_DIVCNT) & 0x8000u) != 0u) {
    }
    return (s64)DS_MMIO_R64(DS_REG_DIV_RESULT);
}

static s32 g3d_mul_32x64c(s32 v32, s64 v64c) {
    s64 tmp = v64c * v32 + 0x80000000LL;
    return (s32)(tmp >> 32);
}

static s32 g3d_mtx_inverse44(ds_ptr src_va, ds_ptr dst_va) {
    s32        tmp[4][4];
    s32        inv_out[4][4];
    const s32 *src = DS_PTR(const s32, src_va);

    for (u32 i = 0u; i < 4u; i++) {
        for (u32 j = 0u; j < 4u; j++) {
            tmp[i][j]     = src[i * 4u + j];
            inv_out[i][j] = (i == j) ? 0x1000 : 0;
        }
    }

    for (u32 i = 0u; i < 4u; i++) {
        s32 max_v   = 0;
        u32 max_row = i;
        for (u32 j = i; j < 4u; j++) {
            s32 v = tmp[j][i];
            if (v < 0) {
                v = -v;
            }
            if (v > max_v) {
                max_row = j;
                max_v   = v;
            }
        }
        if (max_v == 0) {
            return -1;
        }
        if (max_row != i) {
            for (u32 k = 0u; k < 4u; k++) {
                s32 t               = tmp[i][k];
                tmp[i][k]           = tmp[max_row][k];
                tmp[max_row][k]     = t;
                t                   = inv_out[i][k];
                inv_out[i][k]       = inv_out[max_row][k];
                inv_out[max_row][k] = t;
            }
        }

        g3d_inv_async_fx64c(tmp[i][i]);
        s64 inv = g3d_wait_fx64c();
        for (u32 k = 0u; k < 4u; k++) {
            tmp[i][k]     = (s32)((inv * tmp[i][k] + 0x80000000LL) >> 32);
            inv_out[i][k] = (s32)((inv * inv_out[i][k] + 0x80000000LL) >> 32);
        }

        for (u32 j = 0u; j < 4u; j++) {
            if (j != i) {
                s32 f = tmp[j][i];
                for (u32 k = 0u; k < 4u; k++) {
                    tmp[j][k]     -= (s32)(((s64)f * tmp[i][k]) >> 12);
                    inv_out[j][k] -= (s32)(((s64)f * inv_out[i][k]) >> 12);
                }
            }
        }
    }

    s32 *dst = DS_PTR(s32, dst_va);
    for (u32 i = 0u; i < 4u; i++) {
        for (u32 j = 0u; j < 4u; j++) {
            dst[i * 4u + j] = inv_out[i][j];
        }
    }
    return 0;
}

static ds_ptr g3d_glb_get_inv_p(void) {
    ds_ptr glb = DS_ADDR(NNS_G3dGlb);
    u32    fc  = DS_FIELD_R(u32, glb, 0xFCu);
    if ((fc & 0x10u) == 0u) {
        g3d_mtx_inverse44(DS_ADDR(data_027e0c1c), DS_ADDR(data_027e0dd4));
        DS_FIELD_W(u32, glb, 0xFCu, fc | 0x10u);
    }
    return DS_ADDR(data_027e0dd4);
}

static ds_ptr g3d_glb_get_inv_vp(void) {
    ds_ptr glb = DS_ADDR(NNS_G3dGlb);
    u32    fc  = DS_FIELD_R(u32, glb, 0xFCu);
    if ((fc & 0x40u) == 0u) {
        const s32 *inv_v = DS_PTR(const s32, NNS_G3dGlbGetInvV());
        const s32 *inv_p = DS_PTR(const s32, g3d_glb_get_inv_p());
        s32        v44[16];
        for (u32 r = 0u; r < 4u; r++) {
            v44[r * 4u + 0u] = inv_v[r * 3u + 0u];
            v44[r * 4u + 1u] = inv_v[r * 3u + 1u];
            v44[r * 4u + 2u] = inv_v[r * 3u + 2u];
            v44[r * 4u + 3u] = (r == 3u) ? 0x1000 : 0;
        }
        s32 *out = DS_PTR(s32, DS_ADDR(data_027e0e14));
        for (u32 r = 0u; r < 4u; r++) {
            s32 xa = inv_p[r * 4u + 0u];
            s32 ya = inv_p[r * 4u + 1u];
            s32 za = inv_p[r * 4u + 2u];
            s32 wa = inv_p[r * 4u + 3u];
            for (u32 c = 0u; c < 4u; c++) {
                out[r * 4u + c] = (s32)(((s64)xa * v44[0u * 4u + c] + (s64)ya * v44[1u * 4u + c] +
                                         (s64)za * v44[2u * 4u + c] + (s64)wa * v44[3u * 4u + c]) >> 12);
            }
        }
        DS_FIELD_W(u32, glb, 0xFCu, DS_FIELD_R(u32, glb, 0xFCu) | 0x40u);
    }
    return DS_ADDR(data_027e0e14);
}

static void g3d_glb_get_viewport(s32 *x1, s32 *y1, s32 *x2, s32 *y2) {
    u32 vp = DS_FIELD_R(u32, DS_ADDR(NNS_G3dGlb), 0xA0u);
    if (x1 != NULL) {
        *x1 = (s32)(vp & 0xFFu);
    }
    if (y1 != NULL) {
        *y1 = (s32)((vp >> 8) & 0xFFu);
    }
    if (x2 != NULL) {
        *x2 = (s32)((vp >> 16) & 0xFFu);
    }
    if (y2 != NULL) {
        *y2 = (s32)((vp >> 24) & 0xFFu);
    }
}

s32 NNS_G3dScrPosToWorldLine(s32 px, s32 py, ds_ptr p_near_va, ds_ptr p_far_va) {
    s32 x1, y1, x2, y2;
    g3d_glb_get_viewport(&x1, &y1, &x2, &y2);

    s32 h = y2 - y1;
    s32 x = FX_Div((px - x1) << 12, (x2 - x1) << 12);
    s32 y = FX_Div((py + y1 - 191) << 12, (-h) << 12);
    s32 ret = (x < 0 || y < 0 || x > 0x1000 || y > 0x1000) ? -1 : 0;

    x = (x - 0x800) * 2;
    y = (y - 0x800) * 2;

    const s32 *m = DS_PTR(const s32, g3d_glb_get_inv_vp());
    s32        t = (s32)(((s64)x * m[3] + (s64)y * m[7]) >> 12) + m[15];
    g3d_inv_async_fx64c(t - m[11]);

    s32 nx = (s32)(((s64)x * m[0] + (s64)y * m[4]) >> 12) + m[12];
    s32 ny = (s32)(((s64)x * m[1] + (s64)y * m[5]) >> 12) + m[13];
    s32 nz = (s32)(((s64)x * m[2] + (s64)y * m[6]) >> 12) + m[14];

    s32 fx = 0, fy = 0, fz = 0, fw = 0;
    if (p_far_va != 0u) {
        fx = nx + m[8];
        fy = ny + m[9];
        fz = nz + m[10];
        fw = t + m[11];
    }
    nx -= m[8];
    ny -= m[9];
    nz -= m[10];

    s64 inv = g3d_wait_fx64c();
    if (p_far_va != 0u) {
        g3d_inv_async_fx64c(fw);
    }

    s32 *near_p = DS_PTR(s32, p_near_va);
    near_p[0]   = g3d_mul_32x64c(nx, inv);
    near_p[1]   = g3d_mul_32x64c(ny, inv);
    near_p[2]   = g3d_mul_32x64c(nz, inv);

    if (p_far_va != 0u) {
        s64 inv_far = g3d_wait_fx64c();
        s32 *far_p  = DS_PTR(s32, p_far_va);
        far_p[0]    = g3d_mul_32x64c(fx, inv_far);
        far_p[1]    = g3d_mul_32x64c(fy, inv_far);
        far_p[2]    = g3d_mul_32x64c(fz, inv_far);
    }

    return ret;
}

/* --------------------------------------------------------------------------
 * NitroSystem G3D — Resource Dictionaries, Texture/Palette & Model Binding
 * -------------------------------------------------------------------------- */

static ds_ptr g3d_get_res_data_by_idx(ds_ptr dict_va, u32 idx) {
    u16    ofs_entry = DS_FIELD_R(u16, dict_va, 6u);
    ds_ptr hdr_va    = dict_va + ofs_entry;
    u16    size_unit = DS_FIELD_R(u16, hdr_va, 0u);
    return hdr_va + 4u + (u32)size_unit * idx;
}

static ds_ptr g3d_get_res_name_by_idx(ds_ptr dict_va, u32 idx) {
    u16    ofs_entry = DS_FIELD_R(u16, dict_va, 6u);
    ds_ptr hdr_va    = dict_va + ofs_entry;
    u16    ofs_name  = DS_FIELD_R(u16, hdr_va, 2u);
    return hdr_va + ofs_name + idx * 16u;
}

static ds_ptr g3d_get_res_dict_data_by_name(ds_ptr dict_va, ds_ptr name_va) {
    s32 idx = func_020c6458(dict_va, name_va);
    if (idx >= 0) {
        return g3d_get_res_data_by_idx(dict_va, (u32)idx);
    }
    return 0u;
}

s32 func_020c6458(ds_ptr dict_va, ds_ptr name_va) {
    u8         num_entry = DS_FIELD_R(u8, dict_va, 1u);
    const u32 *target    = DS_PTR(const u32, name_va);
    u32        n0        = target[0];
    u32        n1        = target[1];
    u32        n2        = target[2];
    u32        n3        = target[3];

    if (num_entry < 16u) {
        for (u32 i = 0u; i < num_entry; i++) {
            const u32 *cand = DS_PTR(const u32, g3d_get_res_name_by_idx(dict_va, i));
            if (cand[0] == n0 && cand[1] == n1 && cand[2] == n2 && cand[3] == n3) {
                return (s32)i;
            }
        }
        return -1;
    }

    ds_ptr tree_va = dict_va + 8u;
    u8     idx     = DS_FIELD_R(u8, tree_va, 1u);
    if (idx != 0u) {
        ds_ptr prev = tree_va;
        ds_ptr cur  = tree_va + (u32)idx * 4u;
        while (DS_FIELD_R(u8, prev, 0u) > DS_FIELD_R(u8, cur, 0u)) {
            u8  ref_bit = DS_FIELD_R(u8, cur, 0u);
            u32 bit_val = (target[ref_bit >> 5] >> (ref_bit & 0x1Fu)) & 1u;
            u8  child   = DS_FIELD_R(u8, cur, 1u + bit_val);
            prev        = cur;
            cur         = tree_va + (u32)child * 4u;
        }
        u8         entry_idx = DS_FIELD_R(u8, cur, 3u);
        const u32 *cand      = DS_PTR(const u32, g3d_get_res_name_by_idx(dict_va, entry_idx));
        if (cand[0] == n0 && cand[1] == n1 && cand[2] == n2 && cand[3] == n3) {
            return (s32)entry_idx;
        }
    }
    return -1;
}

s32 func_020c6578(s32 res_mdl_file) {
    ds_ptr file_va = (ds_ptr)res_mdl_file;
    u16    ofs_blk = DS_FIELD_R(u16, file_va, 0x0Cu);
    return (s32)(file_va + DS_FIELD_R(u32, file_va, ofs_blk));
}

ds_ptr NNS_G3dGetTex(ds_ptr res_file) {
    u16    ofs_blk = DS_FIELD_R(u16, res_file, 0x0Cu);
    u16    num_blk = DS_FIELD_R(u16, res_file, 0x0Eu);
    ds_ptr blk_tbl = res_file + ofs_blk;
    if (num_blk == 1u) {
        if (DS_FIELD_R(u32, res_file, 0x00u) == 0x30585442u) { /* "BTX0" */
            return res_file + DS_FIELD_R(u32, blk_tbl, 0x00u);
        }
        return 0u;
    }
    return res_file + DS_FIELD_R(u32, blk_tbl, 0x04u);
}

s32 func_020c65c8(s32 res_mdl_file, s32 idx) {
    ds_ptr mdl_set = (ds_ptr)func_020c6578(res_mdl_file);
    u16    off     = DS_FIELD_R(u16, mdl_set, 0x0Eu);
    ds_ptr base    = mdl_set + 8u + off;
    u16    stride  = DS_FIELD_R(u16, base, 0u);
    ds_ptr slot    = base + 4u + (u32)stride * (u32)idx;
    return (s32)(mdl_set + DS_FIELD_R(u32, slot, 0u));
}

s32 func_020c3c48(ds_ptr res_tex_va) {
    return (s32)((u32)DS_FIELD_R(u16, res_tex_va, 0x0Cu) * 8u);
}

s32 func_020c3c54(ds_ptr res_tex_va) {
    return (s32)((u32)DS_FIELD_R(u16, res_tex_va, 0x1Cu) * 8u);
}

void func_020c3c60(ds_ptr res_tex_va, s32 tex_key, s32 tex4x4_key) {
    if (tex_key != 0) {
        DS_FIELD_W(s32, res_tex_va, 0x08u, tex_key);
    }
    if (tex4x4_key != 0) {
        DS_FIELD_W(s32, res_tex_va, 0x18u, tex4x4_key);
    }
}

void NNS_G3dTexLoad(ds_ptr res_tex_va, s32 exec_begin_end) {
    if (exec_begin_end != 0) {
        GX_BeginLoadTex();
    }

    u32 sz_tex = (u32)DS_FIELD_R(u16, res_tex_va, 0x0Cu) * 8u;
    if (sz_tex != 0u) {
        u32 vram_off = (DS_FIELD_R(u32, res_tex_va, 0x08u) & 0xFFFFu) << 3;
        GX_LoadTex(res_tex_va + DS_FIELD_R(u32, res_tex_va, 0x14u), vram_off, sz_tex);
        DS_FIELD_W(u16, res_tex_va, 0x10u, (u16)(DS_FIELD_R(u16, res_tex_va, 0x10u) | 1u));
    }

    u32 sz_4x4 = (u32)DS_FIELD_R(u16, res_tex_va, 0x1Cu) * 8u;
    if (sz_4x4 != 0u) {
        u32 vram_off    = (DS_FIELD_R(u32, res_tex_va, 0x18u) & 0xFFFFu) << 3;
        u32 pal_idx_off = DS_FIELD_R(u32, res_tex_va, 0x28u);
        GX_LoadTex(res_tex_va + DS_FIELD_R(u32, res_tex_va, 0x24u), vram_off, sz_4x4);
        GX_LoadTex(res_tex_va + pal_idx_off,
                   ((vram_off & 0x1FFFFu) >> 1) + 0x20000u + ((vram_off & 0x40000u) >> 2),
                   sz_4x4 >> 1);
        DS_FIELD_W(u16, res_tex_va, 0x20u, (u16)(DS_FIELD_R(u16, res_tex_va, 0x20u) | 1u));
    }

    if (exec_begin_end != 0) {
        GX_EndLoadTex();
    }
}

s32 func_020c3d2c(ds_ptr res_tex_va) {
    return (s32)((u32)DS_FIELD_R(u16, res_tex_va, 0x30u) * 8u);
}

void func_020c3d38(ds_ptr res_tex_va, s32 pltt_key) {
    DS_FIELD_W(s32, res_tex_va, 0x2Cu, pltt_key);
}

void NNS_G3dPlttLoad(ds_ptr res_tex_va, s32 exec_begin_end) {
    if (exec_begin_end != 0) {
        GX_BeginLoadTexPltt();
    }
    u32 vram_off = (DS_FIELD_R(u32, res_tex_va, 0x2Cu) & 0xFFFFu) << 3;
    u32 sz_pltt  = (u32)DS_FIELD_R(u16, res_tex_va, 0x30u) * 8u;
    GX_LoadTexPltt((s32)(res_tex_va + DS_FIELD_R(u32, res_tex_va, 0x38u)), (s32)vram_off, (s32)sz_pltt);
    DS_FIELD_W(u16, res_tex_va, 0x32u, (u16)(DS_FIELD_R(u16, res_tex_va, 0x32u) | 1u));
    if (exec_begin_end != 0) {
        GX_EndLoadTexPltt();
    }
}

static void g3d_bind_tex_entry(ds_ptr mat_va, ds_ptr data_va, ds_ptr tex_va, ds_ptr tex_data_va) {
    ds_ptr mat_dict = mat_va + 4u;
    u32    tex_img  = DS_FIELD_R(u32, tex_data_va, 0u);
    u16    offset   = ((tex_img & 0x1C000000u) != 0x14000000u)
                          ? (u16)DS_FIELD_R(u32, tex_va, 0x08u)
                          : (u16)DS_FIELD_R(u32, tex_va, 0x18u);
    u16    mat_off  = DS_FIELD_R(u16, data_va, 0u);
    u8     cnt      = DS_FIELD_R(u8, data_va, 2u);
    u32    wh       = DS_FIELD_R(u32, tex_data_va, 4u);
    u32    w        = wh & 0x7FFu;
    u32    h        = (wh >> 11) & 0x7FFu;

    for (u32 i = 0u; i < cnt; i++) {
        u8     mat_idx  = DS_FIELD_R(u8, mat_va + mat_off, i);
        ds_ptr mat_data = mat_va + DS_FIELD_R(u32, g3d_get_res_data_by_idx(mat_dict, mat_idx), 0u);

        DS_FIELD_W(u32, mat_data, 0x14u, DS_FIELD_R(u32, mat_data, 0x14u) | (tex_img + offset));
        u16 orig_w = DS_FIELD_R(u16, mat_data, 0x20u);
        u16 orig_h = DS_FIELD_R(u16, mat_data, 0x22u);
        DS_FIELD_W(s32, mat_data, 0x24u, (w != orig_w) ? FX_Div((s32)(w << 12), (s32)((u32)orig_w << 12)) : 0x1000);
        DS_FIELD_W(s32, mat_data, 0x28u, (h != orig_h) ? FX_Div((s32)(h << 12), (s32)((u32)orig_h << 12)) : 0x1000);
    }
    DS_FIELD_W(u8, data_va, 3u, (u8)(DS_FIELD_R(u8, data_va, 3u) | 1u));
}

static s32 g3d_bind_mdl_tex(ds_ptr mdl_va, ds_ptr tex_va) {
    ds_ptr mat_va   = mdl_va + DS_FIELD_R(u32, mdl_va, 8u);
    ds_ptr dict_va  = mat_va + DS_FIELD_R(u16, mat_va, 0u);
    u8     num      = DS_FIELD_R(u8, dict_va, 1u);
    s32    result   = 1;

    for (u32 i = 0u; i < num; i++) {
        ds_ptr tex_data = g3d_get_res_dict_data_by_name(tex_va + 0x3Cu, g3d_get_res_name_by_idx(dict_va, i));
        if (tex_data != 0u) {
            ds_ptr data_va = g3d_get_res_data_by_idx(dict_va, i);
            if ((DS_FIELD_R(u8, data_va, 3u) & 1u) == 0u) {
                g3d_bind_tex_entry(mat_va, data_va, tex_va, tex_data);
            }
        } else {
            result = 0;
        }
    }
    return result;
}

static void g3d_bind_pltt_entry(ds_ptr mat_va, ds_ptr data_va, ds_ptr tex_va, ds_ptr pltt_data_va) {
    u16    spr_off = DS_FIELD_R(u16, data_va, 0u);
    u8     cnt     = DS_FIELD_R(u8, data_va, 2u);
    u16    d       = DS_FIELD_R(u16, pltt_data_va, 0u);
    u16    b       = DS_FIELD_R(u16, pltt_data_va, 2u);
    u16    v       = (u16)DS_FIELD_R(u32, tex_va, 0x2Cu);

    if ((b & 1u) == 0u) {
        d >>= 1;
        v >>= 1;
    }

    u16    sum   = (u16)(d + v);
    u16    idx   = DS_FIELD_R(u16, mat_va, 0x0Au);
    ds_ptr p     = mat_va + 4u + idx;
    u16    w     = DS_FIELD_R(u16, p, 0u);

    for (u32 i = 0u; i < cnt; i++) {
        u8     k        = DS_FIELD_R(u8, mat_va + spr_off, i);
        u32    mat_off  = DS_FIELD_R(u32, p + (u32)w * k, 4u);
        DS_FIELD_W(u16, mat_va + mat_off, 0x1Cu, sum);
    }
    DS_FIELD_W(u8, data_va, 3u, (u8)(DS_FIELD_R(u8, data_va, 3u) | 1u));
}

static s32 g3d_bind_mdl_pltt(ds_ptr mdl_va, ds_ptr tex_va) {
    ds_ptr mat_va   = mdl_va + DS_FIELD_R(u32, mdl_va, 8u);
    ds_ptr dict_va  = mat_va + DS_FIELD_R(u16, mat_va, 2u);
    ds_ptr pltt_dic = tex_va + DS_FIELD_R(u32, tex_va, 0x34u);
    u8     num      = DS_FIELD_R(u8, dict_va, 1u);
    s32    result   = 1;

    for (u32 i = 0u; i < num; i++) {
        ds_ptr pltt_data = g3d_get_res_dict_data_by_name(pltt_dic, g3d_get_res_name_by_idx(dict_va, i));
        if (pltt_data != 0u) {
            ds_ptr data_va = g3d_get_res_data_by_idx(dict_va, i);
            if ((DS_FIELD_R(u8, data_va, 3u) & 1u) == 0u) {
                g3d_bind_pltt_entry(mat_va, data_va, tex_va, pltt_data);
            }
        } else {
            result = 0;
        }
    }
    return result;
}

s32 func_020c4070(s32 res_mdl_set, s32 res_tex) {
    ds_ptr mdl_set = (ds_ptr)res_mdl_set;
    ds_ptr tex_va  = (ds_ptr)res_tex;
    u8     cnt     = DS_FIELD_R(u8, mdl_set, 9u);
    s32    result  = 1;

    if (cnt > 0u) {
        u16    idx    = DS_FIELD_R(u16, mdl_set, 0x0Eu);
        ds_ptr base   = mdl_set + 8u + idx;
        u16    stride = DS_FIELD_R(u16, base, 0u);
        for (u32 i = 0u; i < cnt; i++) {
            u32 off = DS_FIELD_R(u32, base + (u32)stride * i, 4u);
            result &= g3d_bind_mdl_tex(mdl_set + off, tex_va);
            result &= g3d_bind_mdl_pltt(mdl_set + off, tex_va);
        }
    }
    return result;
}

static void g3d_set_mat_flag_field16(ds_ptr res_mdl_va, s32 enable, s32 mask, u32 field_off) {
    u8     cnt  = DS_FIELD_R(u8, res_mdl_va, 0x18u);
    ds_ptr base = res_mdl_va + DS_FIELD_R(u32, res_mdl_va, 8u);
    u16    idx  = DS_FIELD_R(u16, base, 0x0Au);
    ds_ptr tbl  = base + 4u + idx;
    u16    ent  = DS_FIELD_R(u16, tbl, 0u);

    for (u32 i = 0u; i < cnt; i++) {
        u32    v = DS_FIELD_R(u32, tbl + (u32)ent * i, 4u);
        ds_ptr q = base + v + field_off;
        u16    c = *DS_PTR(u16, q);
        *DS_PTR(u16, q) = (enable != 0) ? (u16)(c | (u16)mask) : (u16)(c & (u16)~mask);
    }
}

static void g3d_set_mat_flag_field32(ds_ptr res_mdl_va, s32 enable, s32 mask, u32 field_off) {
    u8     cnt  = DS_FIELD_R(u8, res_mdl_va, 0x18u);
    ds_ptr base = res_mdl_va + DS_FIELD_R(u32, res_mdl_va, 8u);
    u16    idx  = DS_FIELD_R(u16, base, 0x0Au);
    ds_ptr tbl  = base + 4u + idx;
    u16    ent  = DS_FIELD_R(u16, tbl, 0u);

    for (u32 i = 0u; i < cnt; i++) {
        u32    v = DS_FIELD_R(u32, tbl + (u32)ent * i, 4u);
        ds_ptr q = base + v + field_off;
        u32    c = *DS_PTR(u32, q);
        *DS_PTR(u32, q) = (enable != 0) ? (c | (u32)mask) : (c & ~(u32)mask);
    }
}

void func_020c61e0(s32 res_mdl, s32 enable, s32 mask) {
    g3d_set_mat_flag_field16((ds_ptr)res_mdl, enable, mask, 0x1Eu);
}

void func_020c6240(s32 res_mdl, s32 enable, s32 mask) {
    g3d_set_mat_flag_field32((ds_ptr)res_mdl, enable, mask, 0x10u);
}

static void g3d_set_mat_trans_flag(ds_ptr res_mdl_va, u32 idx, s32 enable) {
    ds_ptr base  = res_mdl_va + DS_FIELD_R(u32, res_mdl_va, 8u);
    u16    off   = DS_FIELD_R(u16, base, 0x0Au);
    ds_ptr entry = base + 4u + off;
    u16    count = DS_FIELD_R(u16, entry, 0u);
    u32    rel   = DS_FIELD_R(u32, entry + (u32)count * idx, 4u);
    ds_ptr slot  = base + rel + 0x0Cu;
    u32    v     = *DS_PTR(u32, slot);
    *DS_PTR(u32, slot) = (enable != 0) ? (v | 0x8000u) : (v & ~0x8000u);
}

void func_020c62dc(ds_ptr res_mdl_va, s32 enable) {
    u8 cnt = DS_FIELD_R(u8, res_mdl_va, 0x18u);
    for (u32 i = 0u; i < cnt; i++) {
        g3d_set_mat_trans_flag(res_mdl_va, i, enable);
    }
}

/* --------------------------------------------------------------------------
 * NitroSystem G3D — RenderObj & AnmObj Management + Internal Callbacks
 * -------------------------------------------------------------------------- */

static u32 g3d_anm_obj_calc_size_required(ds_ptr res_anm_va, ds_ptr res_mdl_va) {
    u8 category = DS_FIELD_R(u8, res_anm_va, 0u);
    switch (category) {
        case 0x4Du:
            return ((u32)DS_FIELD_R(u8, res_mdl_va, 0x18u) * 2u + 0x1Cu) & ~3u;
        case 0x4Au:
        case 0x56u:
            return ((u32)DS_FIELD_R(u8, res_mdl_va, 0x17u) * 2u + 0x1Cu) & ~3u;
        default:
            return 0u;
    }
}

ds_ptr NNS_G3dAllocAnmObj(ds_ptr allocator, ds_ptr res_anm, ds_ptr res_mdl) {
    u32 sz = g3d_anm_obj_calc_size_required(res_anm, res_mdl);
    return DS_VCALL(allocator, 0x00u, ds_ptr (*)(ds_ptr, u32), allocator, sz);
}

void func_020c61d4(ds_ptr allocator, ds_ptr obj) {
    DS_VCALL(allocator, 0x04u, void (*)(ds_ptr, ds_ptr), allocator, obj);
}

void ds_g3d_anm_init_bma(ds_ptr anm_obj, ds_ptr res_anm, ds_ptr res_mdl) {
    ds_ptr fn   = DS_GLOBAL(ds_ptr, data_02101310);
    ds_ptr base = res_mdl + DS_FIELD_R(u32, res_mdl, 8u);
    u8     cnt  = DS_FIELD_R(u8, res_mdl, 0x18u);

    DS_FIELD_W(ds_ptr, anm_obj, 0x0Cu, (fn != 0u) ? fn : 0x020C744Cu);
    DS_FIELD_W(u8, anm_obj, 0x19u, cnt);
    MIi_CpuClear16(0u, anm_obj + 0x1Au, (u32)cnt * 2u);

    u8  l_cnt = DS_FIELD_R(u8, res_anm, 8u);
    u16 l_off = DS_FIELD_R(u16, res_anm, 0x0Cu);
    for (u32 i = 0u; i < l_cnt; i++) {
        ds_ptr p    = res_anm + 8u + l_off;
        ds_ptr addr = p + DS_FIELD_R(u16, p, 2u) + i * 16u;
        s32    ret  = func_020c6458(base + 4u, addr);
        if (ret >= 0) {
            DS_FIELD_W(u16, anm_obj + (u32)ret * 2u, 0x1Au, (u16)(i | 0x100u));
        }
    }
}

void ds_g3d_anm_init_btp(ds_ptr anm_obj, ds_ptr res_anm, ds_ptr res_mdl) {
    ds_ptr fn   = DS_GLOBAL(ds_ptr, data_0210130c);
    ds_ptr base = res_mdl + DS_FIELD_R(u32, res_mdl, 8u);
    u8     cnt  = DS_FIELD_R(u8, res_mdl, 0x18u);

    DS_FIELD_W(ds_ptr, anm_obj, 0x0Cu, (fn != 0u) ? fn : 0x020C7A9Cu);
    DS_FIELD_W(u8, anm_obj, 0x19u, cnt);
    DS_FIELD_W(ds_ptr, anm_obj, 0x08u, res_anm);
    MIi_CpuClear16(0u, anm_obj + 0x1Au, (u32)cnt * 2u);

    u8  l_cnt = DS_FIELD_R(u8, res_anm, 0x0Du);
    u16 l_off = DS_FIELD_R(u16, res_anm, 0x12u);
    for (u32 i = 0u; i < l_cnt; i++) {
        ds_ptr p    = res_anm + 0x0Cu + l_off;
        ds_ptr addr = p + DS_FIELD_R(u16, p, 2u) + i * 16u;
        s32    ret  = func_020c6458(base + 4u, addr);
        if (ret >= 0) {
            DS_FIELD_W(u16, anm_obj + (u32)ret * 2u, 0x1Au, (u16)(i | 0x100u));
        }
    }
}

void ds_g3d_anm_init_bta(ds_ptr anm_obj, ds_ptr res_anm, ds_ptr res_mdl) {
    ds_ptr fn   = DS_GLOBAL(ds_ptr, data_02101308);
    ds_ptr base = res_mdl + DS_FIELD_R(u32, res_mdl, 8u);
    u8     cnt  = DS_FIELD_R(u8, res_mdl, 0x18u);

    DS_FIELD_W(ds_ptr, anm_obj, 0x0Cu, (fn != 0u) ? fn : 0x020C78A0u);
    DS_FIELD_W(u8, anm_obj, 0x19u, cnt);
    MIi_CpuClear16(0u, anm_obj + 0x1Au, (u32)cnt * 2u);

    u8  l_cnt = DS_FIELD_R(u8, res_anm, 9u);
    u16 l_off = DS_FIELD_R(u16, res_anm, 0x0Eu);
    for (u32 i = 0u; i < l_cnt; i++) {
        ds_ptr p    = res_anm + 8u + l_off;
        ds_ptr addr = p + DS_FIELD_R(u16, p, 2u) + i * 16u;
        s32    ret  = func_020c6458(base + 4u, addr);
        if (ret >= 0) {
            DS_FIELD_W(u16, anm_obj + (u32)ret * 2u, 0x1Au, (u16)(i | 0x100u));
        }
    }
}

/* NitroSystem texture SRT tracks can store constants, dense samples, or
 * samples every two or four frames with a dense tail. Rotation stores two
 * signed halfwords per sample. */
static u32 tex_srt_sample(ds_ptr base, ds_ptr track, u32 frame, bool rotation) {
    u32 flags = DS_FIELD_R(u32, track, 0u);
    u32 value = DS_FIELD_R(u32, track, 4u);
    if (flags & 0x20000000u) return value;

    u32 step = (flags & 0x40000000u) ? 2u : (flags & 0x80000000u) ? 4u : 1u;
    u32 last = (u16)flags;
    u32 index = frame / step;
    u32 fraction = frame % step;
    if (fraction && frame > last) {
        index = last / step + fraction;
        fraction = 0;
    }

    bool compact = !rotation && (flags & 0x10000000u);
    u32 width = compact ? 2u : 4u;
    ds_ptr sample = base + value + index * width;
    if (!fraction) {
        return compact ? (u32)DS_PTR(s16, sample)[0] : DS_PTR(u32, sample)[0];
    }

    /* ARM averages the midpoint with a one-bit shift, including step 4. */
    if (fraction * 2u == step) {
        step = 2u;
        fraction = 1u;
    }
    u32 shift = step == 2u ? 1u : 2u;
    u32 weight = step - fraction;
    if (rotation) {
        const s16 *pair = DS_PTR(s16, sample);
        s32 sin = ((s32)weight * pair[0] + (s32)fraction * pair[2]) >> shift;
        s32 cos = ((s32)weight * pair[1] + (s32)fraction * pair[3]) >> shift;
        return (u16)sin | (u32)(u16)cos << 16;
    }
    u32 a = compact ? (u32)DS_PTR(s16, sample)[0] : DS_PTR(u32, sample)[0];
    u32 b = compact ? (u32)DS_PTR(s16, sample)[1] : DS_PTR(u32, sample)[1];
    return (u32)((s32)(weight * a + fraction * b) >> shift);
}

void ds_g3d_anm_calc_bta(ds_ptr result, ds_ptr anim, u8 index) {
    ds_ptr data = DS_FIELD_R(ds_ptr, anim, 8u);
    u32 frame = (u32)(DS_FIELD_R(s32, anim, 0u) >> 12);
    ds_ptr entries = data + 8u + DS_FIELD_R(u16, data, 0x0Eu);
    ds_ptr row = entries + 4u + index * (u32)DS_FIELD_R(u16, entries, 0u);
    u32 flags = DS_FIELD_R(u32, result, 0u) | 8u;

    u32 tx = tex_srt_sample(data, row + 0x18u, frame, false);
    u32 ty = tex_srt_sample(data, row + 0x20u, frame, false);
    if (tx == 0 && ty == 0) {
        flags |= 4u;
    } else {
        DS_FIELD_W(u32, result, 0x24u, tx);
        DS_FIELD_W(u32, result, 0x28u, ty);
        flags &= ~4u;
    }

    u32 rotation = tex_srt_sample(data, row + 0x10u, frame, true);
    if (rotation == 0x10000000u) {
        flags |= 2u;
    } else {
        DS_FIELD_W(u32, result, 0x20u, rotation);
        flags &= ~2u;
    }

    u32 sx = tex_srt_sample(data, row, frame, false);
    u32 sy = tex_srt_sample(data, row + 8u, frame, false);
    if (sx == 0x1000u && sy == 0x1000u) {
        flags |= 1u;
    } else {
        DS_FIELD_W(u32, result, 0x18u, sx);
        DS_FIELD_W(u32, result, 0x1Cu, sy);
        flags &= ~1u;
    }
    u32 tex = DS_FIELD_R(u32, result, 0x10u);
    DS_FIELD_W(u32, result, 0x10u, (tex & 0x3FFFFFFFu) | 0x40000000u);
    DS_FIELD_W(u32, result, 0u, flags);
}

/* 0x020C800C builds a 4x4 texture matrix using the eight identity-flag
 * combinations in data_02101518 and submits it as a packed GX command. */
void func_020c800c(ds_ptr result) {
    u32 flags = DS_FIELD_R(u32, result, 0u);
    bool scale_one = flags & 1u;
    s32 sx = scale_one ? 0x1000 : DS_FIELD_R(s32, result, 0x18u);
    s32 sy = scale_one ? 0x1000 : DS_FIELD_R(s32, result, 0x1Cu);
    u32 width = DS_FIELD_R(u16, result, 0x2Cu);
    u32 height = DS_FIELD_R(u16, result, 0x2Eu);

    s32 xx = sx, yy = sy, xy = 0, yx = 0;
    s32 sx_sin = 0, sy_sin = 0;
    if (!(flags & 2u)) {
        s16 sin = DS_FIELD_R(s16, result, 0x20u);
        s16 cos = DS_FIELD_R(s16, result, 0x22u);
        xx = (s32)(((s64)sx * cos) >> 12);
        yy = (s32)(((s64)sy * cos) >> 12);
        sx_sin = (s32)(((s64)sx * sin) >> 12);
        sy_sin = (s32)(((s64)sy * sin) >> 12);
        s32 h_over_w = FX_Div((s32)(height << 12), (s32)(width << 12));
        s32 w_over_h = FX_Div((s32)(width << 12), (s32)(height << 12));
        xy = (s32)((0u - (u32)sy_sin) * (u32)h_over_w) >> 12;
        yx = (s32)((u32)sx_sin * (u32)w_over_h) >> 12;
    }

    u32 tx = ((u32)sx - (u32)sx_sin - (u32)xx) * width * 8u;
    u32 ty = ((u32)sy_sin - (u32)yy - (u32)sy + 0x2000u) * height * 8u;
    if (!(flags & 4u)) {
        s32 x = DS_FIELD_R(s32, result, 0x24u);
        s32 y = DS_FIELD_R(s32, result, 0x28u);
        tx -= width * (u32)(((s64)sx * x) >> 8);
        ty += height * (u32)(((s64)sy * y) >> 8);
    }

    s32 mag_w = DS_FIELD_R(s32, result, 0x30u);
    s32 mag_h = DS_FIELD_R(s32, result, 0x34u);
    ds_ptr mark = ds_stack_mark();
    ds_ptr params = ds_stack_alloc(18u * sizeof(s32));
    s32 *words = DS_PTR(s32, params);
    MIi_CpuClear32(0u, params, 18u * sizeof(s32));
    words[0] = 3;
    words[1] = (s32)(((s64)mag_w * xx) >> 12);
    words[2] = (s32)(((s64)mag_w * xy) >> 12);
    words[5] = (s32)(((s64)mag_h * yx) >> 12);
    words[6] = (s32)(((s64)mag_h * yy) >> 12);
    words[13] = (s32)(((s64)mag_w * (s32)tx) >> 12);
    words[14] = (s32)(((s64)mag_h * (s32)ty) >> 12);
    words[16] = 0x1000;
    words[17] = 2;
    ds_g3d_ge_buffer_op_n((flags & 8u) ? 0x101610u : 0x101810u, params, 18u);
    ds_stack_restore(mark);
}

static u16 g3d_get_mat_col_anm_value(ds_ptr base_va, u32 color, u32 index) {
    if ((color & 0x20000000u) != 0u) {
        return (u16)color;
    }
    const u16 *p = DS_PTR(const u16, base_va + (color & 0xFFFFu));
    if ((color & 0xC0000000u) == 0u) {
        return p[index];
    }
    u32 n = (color & 0x1FFF0000u) >> 16;
    u32 k;
    if ((color & 0x40000000u) != 0u) {
        if ((index & 1u) != 0u) {
            if (index > n) {
                return p[(n >> 1) + 1u];
            }
            k = index >> 1;
        } else {
            return p[index >> 1];
        }
    } else {
        if ((index & 3u) != 0u) {
            if (index > n) {
                return p[(n >> 2) + (index & 3u)];
            }
            if ((index & 1u) != 0u) {
                u32 ia;
                u32 ib;
                if ((index & 2u) != 0u) {
                    ia = (index >> 2) + 1u;
                    ib = index >> 2;
                } else {
                    ia = index >> 2;
                    ib = (index >> 2) + 1u;
                }
                u32 c0 = p[ia];
                u32 c1 = p[ib];
                return (u16)(((((c0 & 0x7C1Fu) * 3u + (c1 & 0x7C1Fu)) >> 2) & 0x7C1Fu) |
                             ((((c0 & 0x03E0u) * 3u + (c1 & 0x03E0u)) >> 2) & 0x03E0u));
            }
            k = index >> 2;
        } else {
            return p[index >> 2];
        }
    }
    u32 c0 = p[k];
    u32 c1 = p[k + 1u];
    return (u16)(((((c0 & 0x7C1Fu) + (c1 & 0x7C1Fu)) >> 1) & 0x7C1Fu) |
                 ((((c0 & 0x03E0u) + (c1 & 0x03E0u)) >> 1) & 0x03E0u));
}

static u16 g3d_get_mat_col_anm_alpha_value(ds_ptr base_va, u32 color, u32 index) {
    if ((color & 0x20000000u) != 0u) {
        return (u16)color;
    }
    const u8 *p = DS_PTR(const u8, base_va + (color & 0xFFFFu));
    if ((color & 0xC0000000u) == 0u) {
        return (u16)p[index];
    }
    u32 n = (color & 0x1FFF0000u) >> 16;
    if ((color & 0x40000000u) != 0u) {
        if ((index & 1u) != 0u) {
            if (index > n) {
                return (u16)p[(n >> 1) + 1u];
            }
            return (u16)(((u32)p[index >> 1] + (u32)p[(index >> 1) + 1u]) >> 1);
        }
        return (u16)p[index >> 1];
    }
    if ((index & 3u) != 0u) {
        if (index > n) {
            return (u16)p[(n >> 2) + (index & 3u)];
        }
        if ((index & 1u) != 0u) {
            u32 ia;
            u32 ib;
            if ((index & 2u) != 0u) {
                ia = (index >> 2) + 1u;
                ib = index >> 2;
            } else {
                ia = index >> 2;
                ib = (index >> 2) + 1u;
            }
            return (u16)(((u32)p[ia] * 3u + (u32)p[ib]) >> 2);
        }
        return (u16)(((u32)p[index >> 2] + (u32)p[(index >> 2) + 1u]) >> 1);
    }
    return (u16)p[index >> 2];
}

void ds_g3d_anm_calc_bma(ds_ptr result, ds_ptr anm_obj, u8 data_idx) {
    ds_ptr anm_va  = DS_FIELD_R(ds_ptr, anm_obj, 8u);
    u32    frame   = (u32)(DS_FIELD_R(s32, anm_obj, 0u) >> 12);
    ds_ptr data_va = g3d_get_res_data_by_idx(anm_va + 8u, (u32)data_idx);

    u32 tag_diff  = DS_FIELD_R(u32, data_va, 0x00u);
    u32 tag_amb   = DS_FIELD_R(u32, data_va, 0x04u);
    u32 tag_spec  = DS_FIELD_R(u32, data_va, 0x08u);
    u32 tag_emi   = DS_FIELD_R(u32, data_va, 0x0Cu);
    u32 tag_alpha = DS_FIELD_R(u32, data_va, 0x10u);

    u32 diff  = g3d_get_mat_col_anm_value(anm_va, tag_diff, frame);
    u32 amb   = g3d_get_mat_col_anm_value(anm_va, tag_amb, frame);
    u32 old0  = DS_FIELD_R(u32, result, 0x04u);
    DS_FIELD_W(u32, result, 0x04u, (old0 & 0x8000u) | diff | (amb << 16));

    u32 emi   = g3d_get_mat_col_anm_value(anm_va, tag_emi, frame);
    u32 spec  = g3d_get_mat_col_anm_value(anm_va, tag_spec, frame);
    u32 old1  = DS_FIELD_R(u32, result, 0x08u);
    DS_FIELD_W(u32, result, 0x08u, (old1 & 0x8000u) | spec | (emi << 16));

    u32 alpha = g3d_get_mat_col_anm_alpha_value(anm_va, tag_alpha, frame);
    u32 attr  = DS_FIELD_R(u32, result, 0x0Cu);
    DS_FIELD_W(u32, result, 0x0Cu, (attr & ~0x001F0000u) | (alpha << 16));
}

void ds_g3d_anm_calc_btp(ds_ptr result, ds_ptr anm_obj, u8 data_idx) {
    ds_ptr res_anm    = DS_FIELD_R(ds_ptr, anm_obj, 8u);
    u32    frame      = ((u32)DS_FIELD_R(s32, anm_obj, 0u) << 4) >> 16;
    u16    dict_off   = DS_FIELD_R(u16, res_anm, 0x12u);
    ds_ptr p          = res_anm + 0x0Cu + dict_off;
    u16    size_unit  = DS_FIELD_R(u16, p, 0u);
    ds_ptr data_va    = p + 4u + (u32)size_unit * (u32)data_idx;
    u16    count      = DS_FIELD_R(u16, data_va, 0u);
    s16    scale      = DS_FIELD_R(s16, data_va, 4u);
    u16    offset     = DS_FIELD_R(u16, data_va, 6u);
    ds_ptr entries_va = res_anm + offset;
    u32    idx        = (u32)((s32)scale * (s32)frame) >> 12;

    while (idx != 0u && DS_FIELD_R(u16, entries_va, idx * 4u) >= frame) {
        idx--;
    }
    while (idx + 1u < count && DS_FIELD_R(u16, entries_va, (idx + 1u) * 4u) <= frame) {
        idx++;
    }

    ds_ptr fv_va       = entries_va + idx * 4u;
    ds_ptr res_tex     = DS_FIELD_R(ds_ptr, anm_obj, 0x14u);
    u8     tex_idx     = DS_FIELD_R(u8, fv_va, 2u);
    ds_ptr tex_name_va = res_anm + DS_FIELD_R(u16, res_anm, 8u) + (u32)tex_idx * 16u;
    ds_ptr p_va        = g3d_get_res_dict_data_by_name(res_tex + 0x3Cu, tex_name_va);

    if (p_va != 0u) {
        u32 p0     = DS_FIELD_R(u32, p_va, 0u);
        u32 p1     = DS_FIELD_R(u32, p_va, 4u);
        u16 sel    = ((p0 & 0x1C000000u) != 0x14000000u) ? (u16)DS_FIELD_R(u32, res_tex, 0x08u)
                                                         : (u16)DS_FIELD_R(u32, res_tex, 0x18u);
        u32 m      = DS_FIELD_R(u32, result, 0x10u) & 0xC00F0000u;
        u16 orig_w = (u16)(p1 & 0x7FFu);
        u16 orig_h = (u16)((p1 >> 11) & 0x7FFu);

        DS_FIELD_W(u32, result, 0x10u, m | (p0 + (u32)sel));
        DS_FIELD_W(u16, result, 0x2Cu, orig_w);
        DS_FIELD_W(u16, result, 0x2Eu, orig_h);
        DS_FIELD_W(s32, result, 0x30u, 0x1000);
        DS_FIELD_W(s32, result, 0x34u, 0x1000);
    }

    u8 pltt_idx = DS_FIELD_R(u8, fv_va, 3u);
    if (pltt_idx != 0xFFu) {
        ds_ptr pltt_name_va = res_anm + DS_FIELD_R(u16, res_anm, 0x0Au) + (u32)pltt_idx * 16u;
        ds_ptr pltt_dict_va = res_tex + DS_FIELD_R(u16, res_tex, 0x34u);
        ds_ptr entry_va     = g3d_get_res_dict_data_by_name(pltt_dict_va, pltt_name_va);
        if (entry_va != 0u) {
            u32 other = (u16)DS_FIELD_R(u32, res_tex, 0x2Cu);
            u32 value = DS_FIELD_R(u16, entry_va, 0u);
            u16 flags = DS_FIELD_R(u16, entry_va, 2u);
            if ((flags & 1u) == 0u) {
                value = (u16)(value >> 1);
                other = (u16)(other >> 1);
            }
            DS_FIELD_W(u32, result, 0x14u, value + other);
        }
    }
}

void ds_g3d_anm_calc_bva(ds_ptr result, ds_ptr anm_obj, u8 data_idx) {
    ds_ptr res_anm  = DS_FIELD_R(ds_ptr, anm_obj, 8u);
    s32    frame    = DS_FIELD_R(s32, anm_obj, 0u) >> 12;
    u16    num_node = DS_FIELD_R(u16, res_anm, 6u);
    u32    bit_idx  = (u32)(frame * (s32)num_node + (s32)data_idx);
    u32    word     = DS_FIELD_R(u32, res_anm + ((bit_idx >> 5) * 4u), 0x0Cu);
    DS_FIELD_W(u32, result, 0u, word & (1u << (bit_idx & 31u)));
}

void ds_g3d_anm_init_bva(ds_ptr anm_obj, ds_ptr res_anm, ds_ptr res_mdl) {
    ds_ptr fn  = DS_GLOBAL(ds_ptr, NNS_G3dFuncAnmVisNsBvaDefault);
    u8     cnt = DS_FIELD_R(u8, res_mdl, 0x17u);

    DS_FIELD_W(ds_ptr, anm_obj, 0x0Cu, (fn != 0u) ? fn : 0x020C7B5Cu);
    DS_FIELD_W(u8, anm_obj, 0x19u, cnt);
    DS_FIELD_W(ds_ptr, anm_obj, 0x08u, res_anm);
    for (u32 i = 0u; i < cnt; i++) {
        DS_FIELD_W(u16, anm_obj + i * 2u, 0x1Au, (u16)(i | 0x100u));
    }
}

void ds_g3d_anm_init_bca(ds_ptr anm_obj, ds_ptr res_anm, ds_ptr res_mdl) {
    ds_ptr fn  = DS_GLOBAL(ds_ptr, NNS_G3dFuncAnmJntNsBcaDefault);
    u8     cnt = DS_FIELD_R(u8, res_mdl, 0x17u);

    DS_FIELD_W(ds_ptr, anm_obj, 0x08u, res_anm);
    DS_FIELD_W(ds_ptr, anm_obj, 0x0Cu, (fn != 0u) ? fn : 0x01FFC534u);
    DS_FIELD_W(u8, anm_obj, 0x19u, cnt);
    MIi_CpuClear16(0u, anm_obj + 0x1Au, (u32)cnt * 2u);

    u16 n_idx = DS_FIELD_R(u16, res_anm, 6u);
    for (u32 i = 0u; i < n_idx; i++) {
        u16 off = DS_FIELD_R(u16, res_anm + 0x14u, i * 2u);
        u32 val = DS_FIELD_R(u32, res_anm, off);
        DS_FIELD_W(u16, anm_obj + i * 2u, 0x1Au, (u16)((val >> 24) | 0x100u));
    }
}

s32 ds_g3d_blend_mat_default(ds_ptr p_res, ds_ptr p_anm_obj, u32 mat_id) {
    s32    ret = 0;
    ds_ptr cur = p_anm_obj;
    while (cur != 0u) {
        u16 map_data = DS_FIELD_R(u16, cur + mat_id * 2u, 0x1Au);
        if ((map_data & 0x100u) != 0u) {
            ds_ptr fn = DS_FIELD_R(ds_ptr, cur, 0x0Cu);
            DS_ICALL(fn, void (*)(ds_ptr, ds_ptr, u8), p_res, cur, (u8)map_data);
            ret = 1;
        }
        cur = DS_FIELD_R(ds_ptr, cur, 0x10u);
    }
    return ret;
}

s32 ds_g3d_blend_vis_default(ds_ptr p_res, ds_ptr p_anm_obj, u32 node_id) {
    s32    ret    = 0;
    ds_ptr cur    = p_anm_obj;
    ds_ptr mark   = ds_stack_mark();
    ds_ptr tmp_va = ds_stack_alloc(4u);

    *DS_PTR(s32, p_res) = 0;
    while (cur != 0u) {
        u16 map_data = DS_FIELD_R(u16, cur + node_id * 2u, 0x1Au);
        if ((map_data & 0x100u) != 0u) {
            ds_ptr fn = DS_FIELD_R(ds_ptr, cur, 0x0Cu);
            DS_ICALL(fn, void (*)(ds_ptr, ds_ptr, u8), tmp_va, cur, (u8)map_data);
            *DS_PTR(s32, p_res) |= *DS_PTR(s32, tmp_va);
            ret = 1;
        }
        cur = DS_FIELD_R(ds_ptr, cur, 0x10u);
    }
    ds_stack_restore(mark);
    return ret;
}

void func_020c38f0(ds_ptr anm_obj, ds_ptr res_anm, ds_ptr res_mdl, ds_ptr res_tex) {
    static const struct {
        u8     id;
        u16    code;
        ds_ptr fn;
    } k_fallback_tbl[5] = {
        { 0x4Du, 0x4D41u, 0x020C73B4u },
        { 0x4Du, 0x5450u, 0x020C78E4u },
        { 0x4Du, 0x5441u, 0x020C7808u },
        { 0x56u, 0x5641u, 0x020C7B10u },
        { 0x4Au, 0x4341u, 0x01FFC534u } /* Note: 0x020c66b0 is Init, 0x01ffc534 is Calc */
    };

    DS_FIELD_W(u32, anm_obj, 0x00u, 0u);
    DS_FIELD_W(s32, anm_obj, 0x04u, 0x1000);
    DS_FIELD_W(ds_ptr, anm_obj, 0x08u, res_anm);
    DS_FIELD_W(u32, anm_obj, 0x10u, 0u);
    DS_FIELD_W(ds_ptr, anm_obj, 0x14u, res_tex);
    DS_FIELD_W(u8, anm_obj, 0x18u, 0x7Fu);

    u8  id   = DS_FIELD_R(u8, res_anm, 0u);
    u16 code = DS_FIELD_R(u16, res_anm, 2u);
    u32 cnt  = DS_GLOBAL(u32, data_021012fc);

    if (cnt != 0u) {
        ds_ptr tbl = DS_ADDR(data_02101320);
        for (u32 i = 0u; i < cnt; i++) {
            ds_ptr ent = tbl + i * 8u;
            if (DS_FIELD_R(u8, ent, 0u) == id && DS_FIELD_R(u16, ent, 2u) == code) {
                ds_ptr fn = DS_FIELD_R(ds_ptr, ent, 4u);
                DS_ICALL(fn, void (*)(ds_ptr, ds_ptr, ds_ptr), anm_obj, res_anm, res_mdl);
                return;
            }
        }
        return;
    }

    for (u32 i = 0u; i < 5u; i++) {
        if (k_fallback_tbl[i].id == id && k_fallback_tbl[i].code == code) {
            ds_ptr fn = (i == 4u) ? 0x020C66B0u : k_fallback_tbl[i].fn;
            DS_ICALL(fn, void (*)(ds_ptr, ds_ptr, ds_ptr), anm_obj, res_anm, res_mdl);
            return;
        }
    }
}

void NNS_G3dRenderObjInit(ds_ptr render_obj, s32 res_mdl) {
    MIi_CpuClear32(0u, render_obj, 0x54u);
    ds_ptr mat_fn = DS_GLOBAL(ds_ptr, NNS_G3dFuncBlendMatDefault);
    ds_ptr jnt_fn = DS_GLOBAL(ds_ptr, NNS_G3dFuncBlendJntDefault);
    ds_ptr vis_fn = DS_GLOBAL(ds_ptr, NNS_G3dFuncBlendVisDefault);
    DS_FIELD_W(ds_ptr, render_obj, 0x0Cu, (mat_fn != 0u) ? mat_fn : 0x020C47D4u);
    DS_FIELD_W(ds_ptr, render_obj, 0x14u, (jnt_fn != 0u) ? jnt_fn : 0x01FFAF7Cu);
    DS_FIELD_W(ds_ptr, render_obj, 0x1Cu, (vis_fn != 0u) ? vis_fn : 0x020C4824u);
    DS_FIELD_W(s32, render_obj, 0x04u, res_mdl);
}

static void g3d_add_link(ds_ptr list_head_va, ds_ptr anm_obj_va) {
    ds_ptr cur = *DS_PTR(ds_ptr, list_head_va);
    if (cur == 0u) {
        *DS_PTR(ds_ptr, list_head_va) = anm_obj_va;
        return;
    }

    ds_ptr next = DS_FIELD_R(ds_ptr, cur, 0x10u);
    u8     prio = DS_FIELD_R(u8, anm_obj_va, 0x18u);

    if (next == 0u) {
        if (DS_FIELD_R(u8, cur, 0x18u) > prio) {
            ds_ptr tail = anm_obj_va;
            while (DS_FIELD_R(ds_ptr, tail, 0x10u) != 0u) {
                tail = DS_FIELD_R(ds_ptr, tail, 0x10u);
            }
            DS_FIELD_W(ds_ptr, tail, 0x10u, cur);
            *DS_PTR(ds_ptr, list_head_va) = anm_obj_va;
        } else {
            DS_FIELD_W(ds_ptr, cur, 0x10u, anm_obj_va);
        }
        return;
    }

    while (next != 0u) {
        if (DS_FIELD_R(u8, next, 0x18u) >= prio) {
            ds_ptr tail = anm_obj_va;
            while (DS_FIELD_R(ds_ptr, tail, 0x10u) != 0u) {
                tail = DS_FIELD_R(ds_ptr, tail, 0x10u);
            }
            DS_FIELD_W(ds_ptr, cur, 0x10u, anm_obj_va);
            DS_FIELD_W(ds_ptr, tail, 0x10u, next);
            return;
        }
        cur  = next;
        next = DS_FIELD_R(ds_ptr, next, 0x10u);
    }
    DS_FIELD_W(ds_ptr, cur, 0x10u, anm_obj_va);
}

static void g3d_update_hint_vec(ds_ptr bits_va, ds_ptr node_va) {
    while (node_va != 0u) {
        u8 cnt = DS_FIELD_R(u8, node_va, 0x19u);
        for (u32 i = 0u; i < cnt; i++) {
            u16 flag = DS_FIELD_R(u16, node_va + i * 2u, 0x1Au);
            if ((flag & 0x100u) != 0u) {
                DS_FIELD_W(u32, bits_va, (i >> 5) * 4u,
                           DS_FIELD_R(u32, bits_va, (i >> 5) * 4u) | (1u << (i & 31u)));
            }
        }
        node_va = DS_FIELD_R(ds_ptr, node_va, 0x10u);
    }
}

void func_020c3af4(s32 render_obj, s32 anm_obj) {
    ds_ptr ro   = (ds_ptr)render_obj;
    ds_ptr ao   = (ds_ptr)anm_obj;
    ds_ptr res  = DS_FIELD_R(ds_ptr, ao, 8u);
    u8     cat  = DS_FIELD_R(u8, res, 0u);

    switch (cat) {
        case 0x4Du:
            g3d_update_hint_vec(ro + 0x3Cu, ao);
            g3d_add_link(ro + 0x08u, ao);
            break;
        case 0x4Au:
            g3d_update_hint_vec(ro + 0x44u, ao);
            g3d_add_link(ro + 0x10u, ao);
            break;
        case 0x56u:
            g3d_update_hint_vec(ro + 0x4Cu, ao);
            g3d_add_link(ro + 0x18u, ao);
            break;
        default:
            break;
    }
}

static s32 g3d_remove_link(ds_ptr list_head_va, ds_ptr anm_obj_va) {
    ds_ptr cur = *DS_PTR(ds_ptr, list_head_va);
    if (cur == 0u) {
        return 0;
    }
    if (cur == anm_obj_va) {
        *DS_PTR(ds_ptr, list_head_va) = DS_FIELD_R(ds_ptr, cur, 0x10u);
        DS_FIELD_W(ds_ptr, anm_obj_va, 0x10u, 0u);
        return 1;
    }
    ds_ptr next = DS_FIELD_R(ds_ptr, cur, 0x10u);
    while (next != 0u) {
        if (next == anm_obj_va) {
            DS_FIELD_W(ds_ptr, cur, 0x10u, DS_FIELD_R(ds_ptr, next, 0x10u));
            DS_FIELD_W(ds_ptr, next, 0x10u, 0u);
            return 1;
        }
        cur  = next;
        next = DS_FIELD_R(ds_ptr, next, 0x10u);
    }
    return 0;
}

void NNS_G3dRenderObjRemoveAnmObj(ds_ptr render_obj, s32 anm_obj) {
    ds_ptr ao = (ds_ptr)anm_obj;
    if (g3d_remove_link(render_obj + 0x08u, ao) == 0 &&
        g3d_remove_link(render_obj + 0x10u, ao) == 0 &&
        g3d_remove_link(render_obj + 0x18u, ao) == 0) {
        return;
    }
    DS_FIELD_W(u32, render_obj, 0u, DS_FIELD_R(u32, render_obj, 0u) | 0x10u);
}

void func_020c3c34(ds_ptr render_obj, s32 cb_func, s32 cb_cmd_unused, s8 cmd, s32 timing) {
    DS_UNUSED(cb_cmd_unused);
    DS_FIELD_W(s32, render_obj, 0x20u, cb_func);
    DS_FIELD_W(s8, render_obj, 0x24u, cmd);
    DS_FIELD_W(s8, render_obj, 0x25u, (s8)timing);
}

/* --------------------------------------------------------------------------
 * NitroSystem G3D — Joint / Model Rest & Animation Data Decoders
 * -------------------------------------------------------------------------- */

static const u8 k_pivot_util[9][4] = {
    { 4u, 5u, 7u, 8u },
    { 3u, 5u, 6u, 8u },
    { 3u, 4u, 6u, 7u },
    { 1u, 2u, 7u, 8u },
    { 0u, 2u, 6u, 8u },
    { 0u, 1u, 6u, 7u },
    { 1u, 2u, 4u, 5u },
    { 0u, 2u, 3u, 5u },
    { 0u, 1u, 3u, 4u }
};

static ds_ptr g3d_rs_current_node_data(void) {
    ds_ptr rs   = DS_GLOBAL(ds_ptr, NNS_G3dRS);
    ds_ptr tab  = DS_FIELD_R(ds_ptr, rs, 0xD4u);
    ds_ptr c    = DS_FIELD_R(ds_ptr, rs, 0x00u);
    u8     cnt  = DS_FIELD_R(u8, c, 1u);
    u32    off  = DS_FIELD_R(u32, g3d_get_res_data_by_idx(tab, cnt), 0u);
    return tab + off;
}

void getMdlTrans_(ds_ptr out_va) {
    ds_ptr tgt   = g3d_rs_current_node_data();
    u16    flags = DS_FIELD_R(u16, tgt, 0u);

    if ((flags & 1u) != 0u) {
        DS_FIELD_W(u32, out_va, 0u, DS_FIELD_R(u32, out_va, 0u) | 4u);
    } else {
        DS_FIELD_W(s32, out_va, 0x4Cu, DS_FIELD_R(s32, tgt, 0x04u));
        DS_FIELD_W(s32, out_va, 0x50u, DS_FIELD_R(s32, tgt, 0x08u));
        DS_FIELD_W(s32, out_va, 0x54u, DS_FIELD_R(s32, tgt, 0x0Cu));
    }
}

void getMdlScale_(ds_ptr out_va) {
    ds_ptr rs    = DS_GLOBAL(ds_ptr, NNS_G3dRS);
    ds_ptr model = DS_FIELD_R(ds_ptr, rs, 0x00u);
    ds_ptr p_nd  = g3d_rs_current_node_data();
    u16    flags = DS_FIELD_R(u16, p_nd, 0u);
    ds_ptr tgt   = p_nd + 4u;

    if ((flags & 1u) == 0u) {
        tgt += 0x0Cu;
    }
    if ((flags & 2u) == 0u) {
        tgt += ((flags & 8u) != 0u) ? 4u : 0x10u;
    }

    ds_ptr fn = DS_FIELD_R(ds_ptr, rs, 0xE8u);
    DS_ICALL(fn, void (*)(ds_ptr, ds_ptr, ds_ptr, u16), out_va, tgt, model, flags);
}

void getMdlRot_(ds_ptr out_va) {
    ds_ptr p_nd = g3d_rs_current_node_data();
    u16    flag = DS_FIELD_R(u16, p_nd, 0u);
    ds_ptr p    = p_nd + 4u;

    if ((flag & 1u) == 0u) {
        p += 0x0Cu;
    }

    if ((flag & 2u) != 0u) {
        DS_FIELD_W(u32, out_va, 0u, DS_FIELD_R(u32, out_va, 0u) | 2u);
        return;
    }

    ds_ptr rot_va = out_va + 0x28u;
    if ((flag & 8u) != 0u) {
        s32        a         = (s32)DS_FIELD_R(s16, p, 0u);
        s32        b         = (s32)DS_FIELD_R(s16, p, 2u);
        u32        idx_pivot = ((u32)flag & 0x00F0u) >> 4;
        ds_ptr     pv_va     = DS_ADDR(pivotUtil_);
        const u8  *pv_row    = (*DS_PTR(const u8, pv_va) != 0u)
                                   ? DS_PTR(const u8, pv_va + idx_pivot * 4u)
                                   : k_pivot_util[idx_pivot];
        s32       *rot       = DS_PTR(s32, rot_va);

        for (u32 i = 0u; i < 9u; i++) {
            rot[i] = 0;
        }
        rot[idx_pivot] = ((flag & 0x0100u) != 0u) ? -0x1000 : 0x1000;
        rot[pv_row[0]] = a;
        rot[pv_row[1]] = b;
        rot[pv_row[2]] = ((flag & 0x0200u) != 0u) ? -b : b;
        rot[pv_row[3]] = ((flag & 0x0400u) != 0u) ? -a : a;
    } else {
        s32 *rot = DS_PTR(s32, rot_va);
        rot[0]   = (s32)DS_FIELD_R(s16, p_nd, 2u);
        for (u32 i = 0u; i < 8u; i++) {
            rot[i + 1u] = (s32)DS_FIELD_R(s16, p, i * 2u);
        }
    }
}

void getTransDataEx_(ds_ptr out_va, s32 time, ds_ptr info_va, ds_ptr data_va) {
    u32    flags = DS_FIELD_R(u32, info_va, 0u);
    ds_ptr base  = data_va + DS_FIELD_R(u32, info_va, 4u);
    u32    idx   = (u32)time >> 12;
    u32    cnt   = (u32)DS_FIELD_R(u16, data_va, 4u);
    s32    cur, nxt;

    if (cnt - 1u == idx) {
        if ((flags & 0xC0000000u) != 0u) {
            if ((flags & 0x40000000u) != 0u) {
                idx = (idx & 1u) + (idx >> 1);
            } else {
                idx = (idx & 3u) + (idx >> 2);
            }
        }
        if ((DS_FIELD_R(u32, data_va, 8u) & 2u) != 0u) {
            s32 frac = time & 0xFFF;
            if ((flags & 0x20000000u) != 0u) {
                cur = (s32)DS_FIELD_R(s16, base, idx * 2u);
                nxt = (s32)DS_FIELD_R(s16, base, 0u);
            } else {
                cur = DS_FIELD_R(s32, base, idx * 4u);
                nxt = DS_FIELD_R(s32, base, 0u);
            }
            *DS_PTR(s32, out_va) = cur + ((frac * (nxt - cur)) >> 12);
        } else {
            cur = ((flags & 0x20000000u) != 0u) ? (s32)DS_FIELD_R(s16, base, idx * 2u)
                                                : DS_FIELD_R(s32, base, idx * 4u);
            *DS_PTR(s32, out_va) = cur;
        }
        return;
    }

    s32 scale = 1;
    s32 shift = 0;
    if ((flags & 0xC0000000u) != 0u) {
        u32 count = (flags & 0x1FFF0000u) >> 16;
        if ((flags & 0x40000000u) != 0u) {
            if (idx >= count) {
                idx = count >> 1;
                time &= 0xFFF;
            } else {
                idx >>= 1;
                time &= 0x1FFF;
                scale = 2;
                shift = 1;
            }
        } else {
            if (idx >= count) {
                idx = (idx & 3u) + (idx >> 2);
                time &= 0xFFF;
            } else {
                idx >>= 2;
                time &= 0x3FFF;
                scale = 4;
                shift = 2;
            }
        }
    } else {
        time &= 0xFFF;
    }

    if ((flags & 0x20000000u) != 0u) {
        cur = (s32)DS_FIELD_R(s16, base, idx * 2u);
        nxt = (s32)DS_FIELD_R(s16, base, (idx + 1u) * 2u);
    } else {
        cur = DS_FIELD_R(s32, base, idx * 4u);
        nxt = DS_FIELD_R(s32, base, (idx + 1u) * 4u);
    }
    *DS_PTR(s32, out_va) = ((cur * scale) + ((time * (nxt - cur)) >> 12)) >> shift;
}

void getScaleData_(ds_ptr out_va, s32 frame, ds_ptr p_va, ds_ptr res_va) {
    u32    f    = (u32)frame >> 12;
    ds_ptr data = res_va + DS_FIELD_R(u32, p_va, 4u);
    u32    info = DS_FIELD_R(u32, p_va, 0u);
    s32   *out  = DS_PTR(s32, out_va);

    if ((info & 0xC0000000u) != 0u) {
        u32 last_interp = (info & 0x1FFF0000u) >> 16;
        if ((info & 0x40000000u) != 0u) {
            if ((f & 1u) != 0u) {
                if (f > last_interp) {
                    f = (last_interp >> 1) + 1u;
                } else {
                    u32 idx = f >> 1;
                    if ((info & 0x20000000u) != 0u) {
                        out[0] = ((s32)DS_FIELD_R(s16, data, idx * 4u + 0u) +
                                  (s32)DS_FIELD_R(s16, data, (idx + 1u) * 4u + 0u)) >> 1;
                        out[1] = ((s32)DS_FIELD_R(s16, data, idx * 4u + 2u) +
                                  (s32)DS_FIELD_R(s16, data, (idx + 1u) * 4u + 2u)) >> 1;
                    } else {
                        out[0] = (DS_FIELD_R(s32, data, idx * 8u + 0u) +
                                  DS_FIELD_R(s32, data, (idx + 1u) * 8u + 0u)) >> 1;
                        out[1] = (DS_FIELD_R(s32, data, idx * 8u + 4u) +
                                  DS_FIELD_R(s32, data, (idx + 1u) * 8u + 4u)) >> 1;
                    }
                    return;
                }
            } else {
                f >>= 1;
            }
        } else {
            if ((f & 3u) != 0u) {
                if (f > last_interp) {
                    f = (last_interp >> 2) + (f & 3u);
                } else if ((f & 1u) != 0u) {
                    u32 a, b;
                    if ((f & 2u) != 0u) {
                        b = f >> 2;
                        a = b + 1u;
                    } else {
                        a = f >> 2;
                        b = a + 1u;
                    }
                    if ((info & 0x20000000u) != 0u) {
                        s32 xa = (s32)DS_FIELD_R(s16, data, a * 4u + 0u);
                        s32 xb = (s32)DS_FIELD_R(s16, data, b * 4u + 0u);
                        out[0] = (xb + (xa + xa * 2)) >> 2;
                        xa     = (s32)DS_FIELD_R(s16, data, a * 4u + 2u);
                        xb     = (s32)DS_FIELD_R(s16, data, b * 4u + 2u);
                        out[1] = (xb + (xa + xa * 2)) >> 2;
                    } else {
                        s64 xa = (s64)DS_FIELD_R(s32, data, a * 8u + 0u);
                        s64 xb = (s64)DS_FIELD_R(s32, data, b * 8u + 0u);
                        out[0] = (s32)((xa * 3 + xb) >> 2);
                        xa     = (s64)DS_FIELD_R(s32, data, a * 8u + 4u);
                        xb     = (s64)DS_FIELD_R(s32, data, b * 8u + 4u);
                        out[1] = (s32)((xa * 3 + xb) >> 2);
                    }
                    return;
                } else {
                    u32 idx = f >> 2;
                    if ((info & 0x20000000u) != 0u) {
                        out[0] = ((s32)DS_FIELD_R(s16, data, idx * 4u + 0u) +
                                  (s32)DS_FIELD_R(s16, data, (idx + 1u) * 4u + 0u)) >> 1;
                        out[1] = ((s32)DS_FIELD_R(s16, data, idx * 4u + 2u) +
                                  (s32)DS_FIELD_R(s16, data, (idx + 1u) * 4u + 2u)) >> 1;
                    } else {
                        out[0] = (DS_FIELD_R(s32, data, idx * 8u + 0u) +
                                  DS_FIELD_R(s32, data, (idx + 1u) * 8u + 0u)) >> 1;
                        out[1] = (DS_FIELD_R(s32, data, idx * 8u + 4u) +
                                  DS_FIELD_R(s32, data, (idx + 1u) * 8u + 4u)) >> 1;
                    }
                    return;
                }
            } else {
                f >>= 2;
            }
        }
    }

    if ((info & 0x20000000u) != 0u) {
        out[0] = (s32)DS_FIELD_R(s16, data, f * 4u + 0u);
        out[1] = (s32)DS_FIELD_R(s16, data, f * 4u + 2u);
    } else {
        out[0] = DS_FIELD_R(s32, data, f * 8u + 0u);
        out[1] = DS_FIELD_R(s32, data, f * 8u + 4u);
    }
}

void getScaleDataEx_(ds_ptr out_va, s32 time, ds_ptr info_va, ds_ptr data_va) {
    u32    flags = DS_FIELD_R(u32, info_va, 0u);
    ds_ptr base  = data_va + DS_FIELD_R(u32, info_va, 4u);
    u32    idx   = (u32)time >> 12;
    u32    cnt   = (u32)DS_FIELD_R(u16, data_va, 4u);
    s32   *out   = DS_PTR(s32, out_va);
    u32    nxt   = 0u;
    s32    scale = 1;
    s32    shift = 0;

    if (cnt - 1u == idx) {
        if ((flags & 0xC0000000u) != 0u) {
            if ((flags & 0x40000000u) != 0u) {
                idx = (idx & 1u) + (idx >> 1);
            } else {
                idx = (idx & 3u) + (idx >> 2);
            }
        }
        if ((DS_FIELD_R(u32, data_va, 8u) & 2u) != 0u) {
            nxt = 0u;
            time &= 0xFFF;
        } else {
            if ((flags & 0x20000000u) != 0u) {
                out[0] = (s32)DS_FIELD_R(s16, base, idx * 4u + 0u);
                out[1] = (s32)DS_FIELD_R(s16, base, idx * 4u + 2u);
            } else {
                out[0] = DS_FIELD_R(s32, base, idx * 8u + 0u);
                out[1] = DS_FIELD_R(s32, base, idx * 8u + 4u);
            }
            return;
        }
    } else if ((flags & 0xC0000000u) != 0u) {
        u32 count = (flags & 0x1FFF0000u) >> 16;
        if ((flags & 0x40000000u) != 0u) {
            if (idx >= count) {
                idx = count >> 1;
                nxt = idx + 1u;
                time &= 0xFFF;
            } else {
                idx >>= 1;
                nxt = idx + 1u;
                time &= 0x1FFF;
                scale = 2;
                shift = 1;
            }
        } else {
            if (idx >= count) {
                idx = (idx & 3u) + (idx >> 2);
                nxt = idx + 1u;
                time &= 0xFFF;
            } else {
                idx >>= 2;
                nxt = idx + 1u;
                time &= 0x3FFF;
                scale = 4;
                shift = 2;
            }
        }
    } else {
        nxt = idx + 1u;
        time &= 0xFFF;
    }

    s32 cur0, cur1, nxt0, nxt1;
    if ((flags & 0x20000000u) != 0u) {
        cur0 = (s32)DS_FIELD_R(s16, base, idx * 4u + 0u);
        cur1 = (s32)DS_FIELD_R(s16, base, idx * 4u + 2u);
        nxt0 = (s32)DS_FIELD_R(s16, base, nxt * 4u + 0u);
        nxt1 = (s32)DS_FIELD_R(s16, base, nxt * 4u + 2u);
    } else {
        cur0 = DS_FIELD_R(s32, base, idx * 8u + 0u);
        cur1 = DS_FIELD_R(s32, base, idx * 8u + 4u);
        nxt0 = DS_FIELD_R(s32, base, nxt * 8u + 0u);
        nxt1 = DS_FIELD_R(s32, base, nxt * 8u + 4u);
    }
    out[0] = ((cur0 * scale) + ((time * (nxt0 - cur0)) >> 12)) >> shift;
    out[1] = ((cur1 * scale) + ((time * (nxt1 - cur1)) >> 12)) >> shift;
}

static s32 g3d_get_rot_data_by_idx(s32 *rot, ds_ptr pivot_rec, ds_ptr packed_rec, u16 info) {
    if ((info & 0x8000u) != 0u) {
        const s16 *data      = DS_PTR(const s16, pivot_rec) + (u32)(info & 0x7FFFu) * 3u;
        ds_ptr     pv_va     = DS_ADDR(pivotUtil_);
        u32        idx_pivot = (u32)data[0] & 0xFu;
        const u8  *pv_row    = (*DS_PTR(const u8, pv_va) != 0u)
                                   ? DS_PTR(const u8, pv_va + idx_pivot * 4u)
                                   : k_pivot_util[idx_pivot];
        s32        a         = data[1];
        s32        b         = data[2];

        for (u32 i = 0u; i < 9u; i++) {
            rot[i] = 0;
        }
        rot[idx_pivot] = ((data[0] & 0x10) != 0) ? -0x1000 : 0x1000;
        rot[pv_row[0]] = a;
        rot[pv_row[1]] = b;
        rot[pv_row[2]] = ((data[0] & 0x20) != 0) ? -b : b;
        rot[pv_row[3]] = ((data[0] & 0x40) != 0) ? -a : a;
        return 0;
    } else {
        const s16 *data = DS_PTR(const s16, packed_rec) + (u32)(info & 0x7FFFu) * 5u;
        s16        v    = data[4];
        rot[4]          = v >> 3;
        s16 r12         = (s16)(v & 7);
        v               = data[0];
        rot[0]          = v >> 3;
        r12             = (s16)((r12 << 3) | (v & 7));
        v               = data[1];
        rot[1]          = v >> 3;
        r12             = (s16)((r12 << 3) | (v & 7));
        v               = data[2];
        rot[2]          = v >> 3;
        r12             = (s16)((r12 << 3) | (v & 7));
        v               = data[3];
        rot[3]          = v >> 3;
        r12             = (s16)((r12 << 3) | (v & 7));
        rot[5]          = ((s32)r12 << 19) >> 19;
        return 1;
    }
}

static void g3d_calc_row2(s32 *m) {
    s32 x = (s32)(((s64)m[1] * m[5] - (s64)m[2] * m[4]) >> 12);
    s32 y = (s32)(((s64)m[2] * m[3] - (s64)m[0] * m[5]) >> 12);
    s32 z = (s32)(((s64)m[0] * m[4] - (s64)m[1] * m[3]) >> 12);
    m[6]  = x;
    m[7]  = y;
    m[8]  = z;
}

void getRotDataEx_(ds_ptr rot_va, s32 frame, ds_ptr rinfo_va, ds_ptr anm_va) {
    u32    info      = DS_FIELD_R(u32, rinfo_va, 0u);
    ds_ptr data_va   = anm_va + DS_FIELD_R(u32, rinfo_va, 4u);
    u32    frame_idx = (u32)frame >> 12;
    u16    num_frame = DS_FIELD_R(u16, anm_va, 4u);
    u32    anm_flag  = DS_FIELD_R(u32, anm_va, 8u);
    ds_ptr pivot_rec = anm_va + DS_FIELD_R(u32, anm_va, 0x0Cu);
    ds_ptr pack_rec  = anm_va + DS_FIELD_R(u32, anm_va, 0x10u);
    s32   *rot       = DS_PTR(s32, rot_va);
    u32    idx1;
    s32    t, w;

    if ((u32)num_frame - 1u == frame_idx) {
        if ((info & 0xC0000000u) != 0u) {
            if ((info & 0x40000000u) != 0u) {
                frame_idx = (frame_idx & 1u) + (frame_idx >> 1);
            } else {
                frame_idx = (frame_idx & 3u) + (frame_idx >> 2);
            }
        }
        if ((anm_flag & 2u) != 0u) {
            idx1 = 0u;
            t    = frame & 0xFFF;
            w    = 1;
        } else {
            u16 r_info = DS_FIELD_R(u16, data_va, frame_idx * 2u);
            if (g3d_get_rot_data_by_idx(rot, pivot_rec, pack_rec, r_info) != 0) {
                g3d_calc_row2(rot);
            }
            return;
        }
    } else if ((info & 0xC0000000u) != 0u) {
        u32 last = (info & 0x1FFF0000u) >> 16;
        if ((info & 0x40000000u) != 0u) {
            if (frame_idx >= last) {
                frame_idx = last >> 1;
                idx1      = frame_idx + 1u;
                t         = frame & 0xFFF;
                w         = 1;
            } else {
                frame_idx >>= 1;
                idx1 = frame_idx + 1u;
                t    = frame & 0x1FFF;
                w    = 2;
            }
        } else {
            if (frame_idx >= last) {
                frame_idx = (frame_idx & 3u) + (frame_idx >> 2);
                idx1      = frame_idx + 1u;
                t         = frame & 0xFFF;
                w         = 1;
            } else {
                frame_idx >>= 2;
                idx1 = frame_idx + 1u;
                t    = frame & 0x3FFF;
                w    = 4;
            }
        }
    } else {
        idx1 = frame_idx + 1u;
        t    = frame & 0xFFF;
        w    = 1;
    }

    s32 tmp0[9];
    s32 tmp1[9];
    s32 not_done = 0;
    not_done |= g3d_get_rot_data_by_idx(tmp0, pivot_rec, pack_rec, DS_FIELD_R(u16, data_va, frame_idx * 2u));
    not_done |= g3d_get_rot_data_by_idx(tmp1, pivot_rec, pack_rec, DS_FIELD_R(u16, data_va, idx1 * 2u));

    for (u32 i = 0u; i < 6u; i++) {
        rot[i] = tmp0[i] * w + (((tmp1[i] - tmp0[i]) * t) >> 12);
    }
    VEC_Normalize(rot_va + 0u, rot_va + 0u);
    VEC_Normalize(rot_va + 12u, rot_va + 12u);

    if (not_done == 0) {
        for (u32 i = 6u; i < 9u; i++) {
            rot[i] = tmp0[i] * w + (((tmp1[i] - tmp0[i]) * t) >> 12);
        }
        VEC_Normalize(rot_va + 24u, rot_va + 24u);
    } else {
        g3d_calc_row2(rot);
    }
}
