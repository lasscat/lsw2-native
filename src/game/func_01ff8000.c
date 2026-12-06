/*
 * Pure native C11 rewrite of func_01ff8000 (0x01ff8000, 1,192 B ITCM hand-asm).
 *
 * TT Games bitstream decompressor (LZ + RLE + dynamic escape-prefix + truncated
 * 7-bit Elias-gamma codes), emitting VRAM-safe 16-bit halfwords (`strh`).
 *
 * Verified instruction-by-instruction against ../lsw2-cpp/build/usa/asm/_dsd_gap@itcm_0.s.
 */
#include "ds_compat.h"
#include "ds_os.h"
#include "game_protos.h"

typedef struct DsBitReader {
    ds_ptr src;
    u32    buf;  /* current 32-bit shift register, next unread bit at bit 31 */
    u32    left; /* unread bits in `buf`, always maintained in 1..32 */
} DsBitReader;

typedef struct DsHwWriter {
    ds_ptr dst;     /* next 16-bit aligned output address */
    u32    pending; /* bit 31 set => 1 pending byte stored in bits 0..7 */
} DsHwWriter;

static inline u32 br_load32(DsBitReader *br) {
    u32 w = DS_FIELD_R(u32, br->src, 0);
    br->src += 4u;
    return w;
}

static inline u32 br_peek_bit(const DsBitReader *br) {
    return br->buf >> 31;
}

static inline u32 br_read_bit(DsBitReader *br) {
    u32 b = br->buf >> 31;
    br->buf <<= 1;
    br->left -= 1u;
    if (br->left == 0u) {
        br->buf  = br_load32(br);
        br->left = 32u;
    }
    return b;
}

static inline u32 br_read_bits(DsBitReader *br, u32 n) {
    if (n == 0u) {
        return 0u;
    }
    if (n < br->left) {
        u32 val = br->buf >> (32u - n);
        br->buf <<= n;
        br->left -= n;
        return val;
    }
    /* Spans or lands exactly on the 32-bit word boundary. */
    u32 hi_bits = br->left;
    u32 val     = br->buf >> (32u - hi_bits);
    br->buf     = br_load32(br);
    u32 lo_bits = n - hi_bits;
    if (lo_bits == 0u) {
        br->left = 32u;
        return val;
    }
    val      = (val << lo_bits) | (br->buf >> (32u - lo_bits));
    br->buf <<= lo_bits;
    br->left = 32u - lo_bits;
    return val;
}

/*
 * Truncated Elias-gamma code (max 7 unary 1-bits):
 *   - Count leading 1-bits up to 7 (`n` in 0..7).
 *   - If `n < 7`, consume the terminating 0-bit; if `n == 7`, no 0-bit follows.
 *   - Read `n` payload bits `p` and return `(1u << n) | p` (range 1..255).
 */
static inline u32 br_read_gamma7(DsBitReader *br) {
    u32 n = 0u;
    while (n < 7u) {
        if (br_read_bit(br) == 0u) {
            break;
        }
        n += 1u;
    }
    if (n == 0u) {
        return 1u;
    }
    return (1u << n) | br_read_bits(br, n);
}

static inline void hw_emit_byte(DsHwWriter *w, u8 byte) {
    if ((w->pending & 0x80000000u) == 0u) {
        w->pending = 0x80000000u | (u32)byte;
    } else {
        u16 pair = (u16)((w->pending & 0xFFu) | ((u32)byte << 8));
        DS_FIELD_W(u16, w->dst, 0, pair);
        w->dst += 2u;
        w->pending = 0u;
    }
}

static inline u8 hw_read_last_byte(const DsHwWriter *w) {
    if ((w->pending & 0x80000000u) != 0u) {
        return (u8)(w->pending & 0xFFu);
    }
    return DS_FIELD_R(u8, w->dst - 1u, 0);
}

static inline u8 hw_read_back_byte(const DsHwWriter *w, u32 dist_plus_1) {
    /* Total logical output pointer is `w->dst + has_pending`. */
    u32 has_pending = w->pending >> 31;
    if (dist_plus_1 == 1u && has_pending != 0u) {
        return (u8)(w->pending & 0xFFu);
    }
    ds_ptr addr = w->dst + has_pending - dist_plus_1;
    return DS_FIELD_R(u8, addr, 0);
}

void func_01ff8000(ds_ptr src, ds_ptr dst, ds_ptr size_ptr) {
    DS_UNUSED(size_ptr);

    DsBitReader br;
    br.src  = src;
    br.buf  = 0u;
    br.left = 32u;

    /*
     * Header word 0:
     *   byte 0 (bits  0.. 7): table_bytes (number of bytes in RLE table, <= 32)
     *   byte 1 (bits  8..15): initial escape_prefix
     *   byte 2 (bits 16..23): extra_dist_bits
     *   byte 3 (bits 24..31): prefix_bits (0..8); suffix_bits = 8 - prefix_bits
     */
    u32 w0 = br_load32(&br);
    u32 w1 = br_load32(&br);
    u32 w2 = br_load32(&br);

    s32 rem             = (s32)(w0 & 0xFFu);
    u32 escape_prefix   = (w0 >> 8) & 0xFFu;
    u32 extra_dist_bits = (w0 >> 16) & 0xFFu;
    u32 prefix_bits     = (w0 >> 24) & 0xFFu;
    u32 suffix_bits     = 8u - prefix_bits;

    /* Exact match to the ARM unrolled 8-byte table copy + conditional word load. */
    u8 table[32];
    u32 r5  = w1;
    u32 r10 = w2;
    for (u32 chunk = 0u; chunk < 4u; chunk++) {
        if (chunk > 0u) {
            r5  = br_load32(&br);
            r10 = br_load32(&br);
        }
        u32 off        = chunk * 8u;
        table[off + 0] = (u8)(r5 & 0xFFu);
        table[off + 1] = (u8)((r5 >> 8) & 0xFFu);
        table[off + 2] = (u8)((r5 >> 16) & 0xFFu);
        table[off + 3] = (u8)((r5 >> 24) & 0xFFu);
        table[off + 4] = (u8)(r10 & 0xFFu);
        table[off + 5] = (u8)((r10 >> 8) & 0xFFu);
        table[off + 6] = (u8)((r10 >> 16) & 0xFFu);
        table[off + 7] = (u8)((r10 >> 24) & 0xFFu);
        rem -= 8;
        if (rem <= 0) {
            break;
        }
    }
    if (rem >= 0) {
        r10 = br_load32(&br);
    }
    br.buf  = r10;
    br.left = 32u;

    DsHwWriter wr;
    wr.dst     = dst;
    wr.pending = 0u;

    for (;;) {
        u32 prefix = (prefix_bits != 0u) ? br_read_bits(&br, prefix_bits) : escape_prefix;
        if (prefix != escape_prefix) {
            u32 lit = (prefix << suffix_bits) | br_read_bits(&br, suffix_bits);
            hw_emit_byte(&wr, (u8)lit);
            continue;
        }

        if (br_peek_bit(&br) != 0u) {
            /* Long LZ match (next 1-bit is part of the gamma7 length code). */
            u32 count   = br_read_gamma7(&br) + 1u;
            u32 dist_hi = br_read_gamma7(&br);
            if (dist_hi == 0xFFu) {
                /* End-of-stream marker. */
                u32 out_bytes = (u32)(wr.dst - dst) + (wr.pending >> 31);
                ds_os_advance_clock(out_bytes * 12u);
                return;
            }
            u32 dist = dist_hi - 1u;
            if (extra_dist_bits != 0u) {
                dist = (dist << extra_dist_bits) | br_read_bits(&br, extra_dist_bits);
            }
            dist = (dist << 8) | br_read_bits(&br, 8u);

            if (dist == 0u) {
                u8 rep = hw_read_last_byte(&wr);
                for (u32 k = 0u; k < count; k++) {
                    hw_emit_byte(&wr, rep);
                }
            } else {
                u32 back = dist + 1u;
                for (u32 k = 0u; k < count; k++) {
                    hw_emit_byte(&wr, hw_read_back_byte(&wr, back));
                }
            }
            continue;
        }

        /* Next bit is 0: consume 2 bits (`00` vs `01`). */
        u32 tag2 = br_read_bits(&br, 2u);
        if (tag2 == 0u) {
            /* `00`: Short 2-byte LZ match with 8-bit distance. */
            u32 dist = br_read_bits(&br, 8u);
            if (dist == 0u) {
                u8 rep = hw_read_last_byte(&wr);
                hw_emit_byte(&wr, rep);
                hw_emit_byte(&wr, rep);
            } else {
                u32 back = dist + 1u;
                hw_emit_byte(&wr, hw_read_back_byte(&wr, back));
                hw_emit_byte(&wr, hw_read_back_byte(&wr, back));
            }
            continue;
        }

        /* `01`: Check 3rd bit (`010` = escaped literal + new prefix; `011` = RLE fill). */
        if (br_read_bit(&br) == 0u) {
            u32 old_prefix = escape_prefix;
            escape_prefix  = br_read_bits(&br, prefix_bits);
            u32 lit        = (old_prefix << suffix_bits) | br_read_bits(&br, suffix_bits);
            hw_emit_byte(&wr, (u8)lit);
            continue;
        }

        /* `011`: RLE byte fill. */
        u32 run = br_read_gamma7(&br);
        if (run >= 0x80u) {
            u32 low8 = ((run - 0x80u) << 1) | br_read_bit(&br);
            u32 hi   = br_read_gamma7(&br) - 1u;
            run      = low8 | (hi << 8);
        }
        u32 count = run + 1u;
        u32 sym   = br_read_gamma7(&br);
        u8  fill;
        if (sym < 0x20u) {
            fill = table[sym - 1u];
        } else {
            fill = (u8)(((sym - 0x20u) << 3) | br_read_bits(&br, 3u));
        }
        for (u32 k = 0u; k < count; k++) {
            hw_emit_byte(&wr, fill);
        }
    }
}
