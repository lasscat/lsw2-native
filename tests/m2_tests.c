/*
 * lsw2-native: Milestone M2 Unit & Vector Verification Suite.
 *
 * Tests all 7 M2 functions:
 *   - func_01ff8000 (1,192 B ITCM bitstream decompressor: literals, dynamic
 *     escape-prefix rotation, short 2-byte LZ, long LZ + extra_dist_bits,
 *     dist=0 prev-byte repeat, overlapping LZ copy, RLE table 1..31, RLE
 *     direct >=32, extended RLE >=128, prefix_bits=0/4/8, table_bytes=4/8/32,
 *     word-boundary crossing inside gamma7)
 *   - func_01ffd2c8 (OS_IrqHandler: IME gate, lowest-bit selection, IF ack, dispatch)
 *   - func_01ffd324 (OS_IrqHandler_ThreadSwitch: wakeup queue, callback, ctx switch)
 *   - func_02001070 (guard prologue -> func_02001084)
 *   - func_0207c438 (-0x28 this-adjusting thunk -> func_0207c018)
 *   - func_0204f7dc (ray-plane intersection + +/- 1/32 normal nudge, +/- normals)
 *   - func_0203c17c (state machine: try_grab -> STATE_5 -> FX_Div interp -> hit -> STATE_6)
 */
#include "ds_compat.h"
#include "game_protos.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static int g_asserts = 0;

#define CHECK(cond)                                                         \
    do {                                                                    \
        g_asserts++;                                                        \
        if (!(cond)) {                                                      \
            fprintf(stderr, "FAIL %s:%d: %s\n", __FILE__, __LINE__, #cond); \
            exit(1);                                                        \
        }                                                                   \
    } while (0)

/* --------------------------------------------------------------------------
 * Bitstream encoder helper for building exact func_01ff8000 test vectors
 * -------------------------------------------------------------------------- */
typedef struct BitWriter {
    u32 words[256];
    u32 word_count;
    u32 cur;
    u32 bits_in_cur;
} BitWriter;

static void bw_init(BitWriter *bw) {
    memset(bw, 0, sizeof(*bw));
}

static void bw_put_word(BitWriter *bw, u32 w) {
    CHECK(bw->bits_in_cur == 0u);
    CHECK(bw->word_count < 256u);
    bw->words[bw->word_count++] = w;
}

static void bw_put_bits(BitWriter *bw, u32 val, u32 n) {
    for (u32 i = 0u; i < n; i++) {
        u32 bit = (val >> (n - 1u - i)) & 1u;
        bw->cur = (bw->cur << 1) | bit;
        bw->bits_in_cur += 1u;
        if (bw->bits_in_cur == 32u) {
            CHECK(bw->word_count < 256u);
            bw->words[bw->word_count++] = bw->cur;
            bw->cur                     = 0u;
            bw->bits_in_cur             = 0u;
        }
    }
}

static void bw_put_gamma7(BitWriter *bw, u32 val) {
    CHECK(val >= 1u && val <= 255u);
    u32 n = 0u;
    while ((1u << (n + 1u)) <= val) {
        n += 1u;
    }
    for (u32 i = 0u; i < n; i++) {
        bw_put_bits(bw, 1u, 1u);
    }
    if (n < 7u) {
        bw_put_bits(bw, 0u, 1u);
    }
    if (n > 0u) {
        bw_put_bits(bw, val & ((1u << n) - 1u), n);
    }
}

static void bw_flush(BitWriter *bw) {
    if (bw->bits_in_cur > 0u) {
        bw->words[bw->word_count++] = bw->cur << (32u - bw->bits_in_cur);
        bw->cur                     = 0u;
        bw->bits_in_cur             = 0u;
    }
    /* One extra zero word as safe read-ahead guard (matching ROM stream padding). */
    bw->words[bw->word_count++] = 0u;
}

static void bw_copy_to_ds(const BitWriter *bw, ds_ptr va) {
    for (u32 i = 0u; i < bw->word_count; i++) {
        DS_FIELD_W(u32, va, i * 4u, bw->words[i]);
    }
}

static void bw_put_eos(BitWriter *bw, u32 esc, u32 pbits) {
    if (pbits > 0u) {
        bw_put_bits(bw, esc, pbits);
    }
    /* Long LZ match with length gamma7 >= 2 (starts with 1-bit) and dist_hi == 0xFF */
    bw_put_gamma7(bw, 2u);
    bw_put_gamma7(bw, 0xFFu);
}

/* --------------------------------------------------------------------------
 * Mocks for external callees of M2 functions
 * -------------------------------------------------------------------------- */
static int    g_irq_calls     = 0;
static int    g_swcb_calls    = 0;
static ds_ptr g_swcb_cur      = 0;
static ds_ptr g_swcb_next     = 0;
static int    g_cp_save_calls = 0;
static int    g_cp_rest_calls = 0;
static int    g_os_save_calls = 0;
static int    g_os_load_calls = 0;
static ds_ptr g_os_load_ctx   = 0;

static void mock_irq_handler_1(void) {
    g_irq_calls += 1;
}

static void mock_irq_handler_5(void) {
    g_irq_calls += 100;
}

static void mock_switch_cb(ds_ptr cur, ds_ptr next) {
    g_swcb_calls += 1;
    g_swcb_cur  = cur;
    g_swcb_next = next;
}

void CP_SaveContext(ds_ptr ctx) {
    DS_UNUSED(ctx);
    g_cp_save_calls += 1;
}

void CPi_RestoreContext(ds_ptr ctx) {
    DS_UNUSED(ctx);
    g_cp_rest_calls += 1;
}

s32 OS_SaveContext(ds_ptr ctx) {
    DS_UNUSED(ctx);
    g_os_save_calls += 1;
    return 0; /* initial save returns 0 -> trigger restore */
}

void OS_LoadContext(ds_ptr ctx) {
    g_os_load_calls += 1;
    g_os_load_ctx = ctx;
}

static int    g_fir_calls = 0;
static ds_ptr g_fir_dst   = 0;
static u32    g_fir_len   = 0;
void func_02001084(ds_ptr dst, ds_ptr src, u32 len, ds_ptr coeff, ds_ptr hist) {
    DS_UNUSED(src);
    DS_UNUSED(coeff);
    DS_UNUSED(hist);
    g_fir_calls += 1;
    g_fir_dst = dst;
    g_fir_len = len;
}

static int    g_thunk_calls = 0;
static ds_ptr g_thunk_arg0  = 0;
static s32    g_thunk_arg1  = 0;
static s32    g_thunk_arg2  = 0;
void func_0207c018(ds_ptr arg0, s32 arg1, s32 arg2) {
    g_thunk_calls += 1;
    g_thunk_arg0 = arg0;
    g_thunk_arg1 = arg1;
    g_thunk_arg2 = arg2;
}

s32 FX_Div(s32 num, s32 den) {
    return (s32)ds_hw_div64(((s64)num) << 12, (s64)den);
}

/* Mocks for func_0203c17c */
static int g_ent_action_calls   = 0;
static s32 g_ent_last_action    = -1;
static int g_ent_interact_calls = 0;
static int g_ent_unk44_calls    = 0;
static int g_pad_update_calls   = 0;

static void mock_ent_action(ds_ptr self, s32 a0, s32 a1, s32 a2, s32 a3) {
    DS_UNUSED(self);
    DS_UNUSED(a1);
    DS_UNUSED(a2);
    DS_UNUSED(a3);
    g_ent_action_calls += 1;
    g_ent_last_action = a0;
}

static void mock_ent_interact(ds_ptr self, ds_ptr other, s32 a1, s32 a2) {
    DS_UNUSED(self);
    DS_UNUSED(other);
    DS_UNUSED(a1);
    DS_UNUSED(a2);
    g_ent_interact_calls += 1;
}

static s32 mock_ent_unk44(ds_ptr self) {
    DS_UNUSED(self);
    g_ent_unk44_calls += 1;
    return 77;
}

void func_02004b78(ds_ptr obj, s32 arg1) {
    DS_UNUSED(obj);
    DS_UNUSED(arg1);
}

s32 func_02018210(ds_ptr self, u16 a1, u16 a2, ...) {
    DS_UNUSED(self);
    DS_UNUSED(a1);
    DS_UNUSED(a2);
    return 0;
}

void func_0204a5f8(ds_ptr pad, ds_ptr dir) {
    DS_UNUSED(pad);
    DS_UNUSED(dir);
}

void func_0204a62c(ds_ptr pad, ds_ptr obj) {
    DS_UNUSED(pad);
    DS_UNUSED(obj);
    g_pad_update_calls += 1;
}

s32 func_02062b3c(u32 arg0) {
    DS_UNUSED(arg0);
    return 1;
}

s16 func_020985d8(s32 a, s32 b) {
    DS_UNUSED(a);
    DS_UNUSED(b);
    return 0;
}

/* --------------------------------------------------------------------------
 * Test 1: func_01ff8000 (Exhaustive Bitstream Decompressor Vectors)
 * -------------------------------------------------------------------------- */
static void test_func_01ff8000_vectors(void) {
    ds_arena_reset();

    /*
     * Vector A: table_bytes=4 (1 word -> w2 is first bitstream word!),
     *           initial escape=0xA, extra_dist_bits=0, prefix_bits=4 (suffix=4).
     * Exercises:
     *   - Plain literals (`0x12`, `0x34`)
     *   - Escaped literal (`0xA5`) rotating escape prefix from `0xA` -> `0x3`
     *   - Short 2-byte LZ match (`00`) with dist=0 (repeat `0xA5` x2)
     *   - Short 2-byte LZ match (`00`) with dist=4 (copy `0x12, 0x34`)
     *   - Long LZ overlapping copy (count=6, dist=1 -> repeats `0x12, 0x34` x3)
     *   - RLE fill from table[1] (`0xBB`, count=5)
     *   - RLE fill direct byte (`0xE7` = ((0x3C - 0x20) << 3) | 7, count=3)
     *   - Extended RLE fill (count=260 -> run=259 -> low8=3, hi=1 -> run_gamma=0x81 + bit 1, hi_gamma=2)
     *   - EOS marker
     */
    {
        BitWriter bw;
        bw_init(&bw);
        /* Header word 0: table_bytes=4, esc=0xA, extra_dist=0, prefix_bits=4 */
        bw_put_word(&bw, 4u | (0xAu << 8) | (0u << 16) | (4u << 24));
        /* Table word 1: table[0..3] = {0xAA, 0xBB, 0xCC, 0xDD} */
        bw_put_word(&bw, 0xDDCCBBAAu);
        /* Bitstream starts IMMEDIATELY in word 2! */
        u32 esc = 0xAu;
        /* Literal 0x12 */
        bw_put_bits(&bw, 0x1u, 4u);
        bw_put_bits(&bw, 0x2u, 4u);
        /* Literal 0x34 */
        bw_put_bits(&bw, 0x3u, 4u);
        bw_put_bits(&bw, 0x4u, 4u);
        /* Escaped literal 0xA5, rotating escape prefix to 0x3 */
        bw_put_bits(&bw, esc, 4u);
        bw_put_bits(&bw, 0x2u, 3u); /* 010 */
        esc = 0x3u;
        bw_put_bits(&bw, esc, 4u);  /* new escape_prefix */
        bw_put_bits(&bw, 0x5u, 4u); /* suffix -> emits 0xA5 */
        /* Short 2-byte LZ match dist=0 (repeats 0xA5 x2) */
        bw_put_bits(&bw, esc, 4u);
        bw_put_bits(&bw, 0x0u, 2u); /* 00 */
        bw_put_bits(&bw, 0x00u, 8u);
        /* Short 2-byte LZ match dist=4 (out_pos=5 -> back=5 -> copies 0x12, 0x34) */
        bw_put_bits(&bw, esc, 4u);
        bw_put_bits(&bw, 0x0u, 2u); /* 00 */
        bw_put_bits(&bw, 4u, 8u);
        /* Long LZ overlapping copy: count=6 (gamma7(5)), dist=1 (dist_hi=1 -> 0, lo=1) */
        bw_put_bits(&bw, esc, 4u);
        bw_put_gamma7(&bw, 5u);     /* count = 5 + 1 = 6 */
        bw_put_gamma7(&bw, 1u);     /* dist_hi - 1 = 0 */
        bw_put_bits(&bw, 1u, 8u);   /* dist = 1 -> stride 2 copy of 0x12, 0x34 x3 */
        /* RLE fill from table[1] (sym=2 -> table[1]=0xBB), count=5 (gamma7(4)) */
        bw_put_bits(&bw, esc, 4u);
        bw_put_bits(&bw, 0x3u, 3u); /* 011 */
        bw_put_gamma7(&bw, 4u);     /* count = 4 + 1 = 5 */
        bw_put_gamma7(&bw, 2u);     /* table[2 - 1] = 0xBB */
        /* RLE fill direct byte 0xE7 = ((0x3C - 0x20) << 3) | 7, count=3 (gamma7(2)) */
        bw_put_bits(&bw, esc, 4u);
        bw_put_bits(&bw, 0x3u, 3u); /* 011 */
        bw_put_gamma7(&bw, 2u);     /* count = 2 + 1 = 3 */
        bw_put_gamma7(&bw, 0x3Cu);  /* (0x3C - 0x20) = 0x1C -> <<3 = 0xE0 */
        bw_put_bits(&bw, 7u, 3u);   /* | 7 = 0xE7 */
        /* Extended RLE fill: count=260 -> run=259 = (1 << 8) | 3 -> low8=3, hi=1 */
        bw_put_bits(&bw, esc, 4u);
        bw_put_bits(&bw, 0x3u, 3u); /* 011 */
        bw_put_gamma7(&bw, 0x80u + (3u >> 1));
        bw_put_bits(&bw, 3u & 1u, 1u);
        bw_put_gamma7(&bw, 1u + 1u); /* hi + 1 = 2 */
        bw_put_gamma7(&bw, 4u);      /* table[3] = 0xDD */
        /* EOS */
        bw_put_eos(&bw, esc, 4u);
        bw_flush(&bw);

        ds_ptr src_va = 0x02180000u;
        ds_ptr dst_va = 0x02190000u;
        bw_copy_to_ds(&bw, src_va);
        func_01ff8000(src_va, dst_va, 0u);

        u8 expected[281];
        u32 pos = 0u;
        expected[pos++] = 0x12;
        expected[pos++] = 0x34;
        expected[pos++] = 0xA5;
        expected[pos++] = 0xA5;
        expected[pos++] = 0xA5;
        expected[pos++] = 0x12;
        expected[pos++] = 0x34;
        for (int k = 0; k < 3; k++) {
            expected[pos++] = 0x12;
            expected[pos++] = 0x34;
        }
        for (int k = 0; k < 5; k++) expected[pos++] = 0xBB;
        for (int k = 0; k < 3; k++) expected[pos++] = 0xE7;
        for (int k = 0; k < 260; k++) expected[pos++] = 0xDD;
        CHECK(pos == 281u);

        /* Note: total emitted is 281 bytes (odd), so 280 bytes (140 halfwords) are flushed! */
        const u8 *actual = DS_PTR(const u8, dst_va);
        CHECK(memcmp(actual, expected, 280) == 0);
        CHECK(actual[280] == 0u); /* 281st byte remained pending (VRAM-safe halfword store) */
    }

    /*
     * Vector B: table_bytes=8 (rem==0 -> w3 is first bitstream word!),
     *           prefix_bits=0 (always-escape mode), extra_dist_bits=3 (11-bit distance).
     */
    {
        BitWriter bw;
        bw_init(&bw);
        bw_put_word(&bw, 8u | (0u << 8) | (3u << 16) | (0u << 24));
        bw_put_word(&bw, 0x44332211u); /* table[0..3] */
        bw_put_word(&bw, 0x88776655u); /* table[4..7] */
        /* Word 3 starts bitstream: */
        /* Emit 280 bytes of table[5] = 0x66 via extended RLE (run=279 = (1<<8)|23) */
        bw_put_bits(&bw, 0x3u, 3u); /* 011 */
        bw_put_gamma7(&bw, 0x80u + (23u >> 1));
        bw_put_bits(&bw, 23u & 1u, 1u);
        bw_put_gamma7(&bw, 2u); /* hi = 1 */
        bw_put_gamma7(&bw, 6u); /* table[5] = 0x66 */
        /* Escaped literal 0x99 (prefix_bits=0 -> 8 suffix bits!) */
        bw_put_bits(&bw, 0x2u, 3u); /* 010 */
        bw_put_bits(&bw, 0x99u, 8u);
        /* Escaped literal 0x77 */
        bw_put_bits(&bw, 0x2u, 3u);
        bw_put_bits(&bw, 0x77u, 8u);
        /* Long LZ match with 11-bit distance: dist = 281 (0x119 -> hi=0, extra3=1, lo8=0x19), count=4 */
        /* out_pos = 282; back = 282 -> copies bytes[0..3] = 0x66 x4 */
        bw_put_gamma7(&bw, 3u);      /* count = 4 */
        bw_put_gamma7(&bw, 1u);      /* dist_hi - 1 = 0 */
        bw_put_bits(&bw, 1u, 3u);    /* extra_dist_bits = 3 -> 0x100 */
        bw_put_bits(&bw, 0x19u, 8u); /* dist = 0x119 = 281 */
        /* EOS */
        bw_put_eos(&bw, 0u, 0u);
        bw_flush(&bw);

        ds_ptr src_va = 0x021A0000u;
        ds_ptr dst_va = 0x021B0000u;
        bw_copy_to_ds(&bw, src_va);
        func_01ff8000(src_va, dst_va, 0u);

        const u8 *out = DS_PTR(const u8, dst_va);
        for (int k = 0; k < 280; k++) CHECK(out[k] == 0x66);
        CHECK(out[280] == 0x99);
        CHECK(out[281] == 0x77);
        for (int k = 282; k < 286; k++) CHECK(out[k] == 0x66);
    }

    /*
     * Vector C: table_bytes=32 (all 4 unrolled header chunks -> w9 starts bitstream!),
     *           prefix_bits=8 (suffix_bits=0 edge case!).
     */
    {
        BitWriter bw;
        bw_init(&bw);
        bw_put_word(&bw, 32u | (0xFFu << 8) | (0u << 16) | (8u << 24));
        for (u32 w = 0u; w < 8u; w++) {
            u32 b0 = w * 4u + 1u;
            bw_put_word(&bw, b0 | ((b0 + 1u) << 8) | ((b0 + 2u) << 16) | ((b0 + 3u) << 24));
        }
        /* Word 9 starts bitstream: emit literal 0x42, literal 0x7F, then RLE of table[30]=31 (sym=31) x4 */
        bw_put_bits(&bw, 0x42u, 8u);
        bw_put_bits(&bw, 0x7Fu, 8u);
        bw_put_bits(&bw, 0xFFu, 8u); /* escape */
        bw_put_bits(&bw, 0x3u, 3u);  /* 011 RLE */
        bw_put_gamma7(&bw, 3u);      /* count = 4 */
        bw_put_gamma7(&bw, 31u);     /* table[30] = 31 */
        bw_put_eos(&bw, 0xFFu, 8u);
        bw_flush(&bw);

        ds_ptr src_va = 0x021C0000u;
        ds_ptr dst_va = 0x021D0000u;
        bw_copy_to_ds(&bw, src_va);
        func_01ff8000(src_va, dst_va, 0u);

        const u8 *out = DS_PTR(const u8, dst_va);
        CHECK(out[0] == 0x42);
        CHECK(out[1] == 0x7F);
        CHECK(out[2] == 31 && out[3] == 31 && out[4] == 31 && out[5] == 31);
    }
}

/* --------------------------------------------------------------------------
 * Test 2: func_01ffd2c8 & func_01ffd324 (IRQ Handler + Thread Switch)
 * -------------------------------------------------------------------------- */
static void test_irq_and_thread_switch(void) {
    ds_arena_reset();
    g_irq_calls = g_swcb_calls = g_cp_save_calls = g_cp_rest_calls = g_os_save_calls = g_os_load_calls = 0;

    ds_ptr fn1_va = 0x020A1001u & ~1u;
    ds_ptr fn5_va = 0x020A1020u;
    ds_ptr cb_va  = 0x020A1040u;
    ds_register_fn(fn1_va, (void *)mock_irq_handler_1);
    ds_register_fn(fn5_va, (void *)mock_irq_handler_5);
    ds_register_fn(cb_va, (void *)mock_switch_cb);

    DS_PTR(ds_ptr, DS_ADDR(OS_IRQTable))[1] = fn1_va;
    DS_PTR(ds_ptr, DS_ADDR(OS_IRQTable))[5] = fn5_va;

    /* Set up two threads: cur (t1) running, t2 sleeping in OSi_IrqThreadQueue */
    ds_ptr t1_va = 0x021E0000u;
    ds_ptr t2_va = 0x021E0100u;
    DS_FIELD_W(u32, t1_va, 0x64, 1u);    /* READY */
    DS_FIELD_W(ds_ptr, t1_va, 0x68, 0u); /* tail of list */
    DS_FIELD_W(u32, t2_va, 0x64, 0u);    /* WAITING */
    DS_FIELD_W(ds_ptr, t2_va, 0x68, t1_va); /* higher priority than t1 in list */
    DS_FIELD_W(ds_ptr, t2_va, 0x78, DS_ADDR(OSi_IrqThreadQueue));
    DS_FIELD_W(ds_ptr, t2_va, 0x80, 0u);

    DS_FIELD_W(ds_ptr, DS_ADDR(OSi_IrqThreadQueue), 0x00, t2_va);
    DS_FIELD_W(ds_ptr, DS_ADDR(OSi_IrqThreadQueue), 0x04, t2_va);
    DS_FIELD_W(u16, DS_ADDR(OSi_ThreadInfo), 0x00, 0u);
    DS_FIELD_W(ds_ptr, DS_ADDR(OSi_ThreadInfo), 0x04, t1_va); /* current = t1 */
    DS_FIELD_W(ds_ptr, DS_ADDR(OSi_ThreadInfo), 0x08, t2_va); /* list head = t2 -> t1 */
    DS_FIELD_W(ds_ptr, DS_ADDR(OSi_ThreadInfo), 0x0C, cb_va);

    /* Gate check: IME = 0 must do nothing */
    DS_MMIO_W32(DS_REG_IME, 0u);
    DS_MMIO_W32(DS_REG_IE, (1u << 1) | (1u << 5));
    DS_MMIO_W32(DS_REG_IF, (1u << 1) | (1u << 5));
    func_01ffd2c8();
    CHECK(g_irq_calls == 0);

    /* Enable IME = 1: must pick lowest bit (bit 1), ack IF bit 1, wake t2, switch t1 -> t2 */
    DS_MMIO_W32(DS_REG_IME, 1u);
    func_01ffd2c8();
    CHECK(g_irq_calls == 1);
    CHECK(DS_MMIO_R32(DS_REG_IF) == (1u << 1));
    CHECK(DS_FIELD_R(u32, t2_va, 0x64) == 1u);
    CHECK(DS_FIELD_R(ds_ptr, DS_ADDR(OSi_IrqThreadQueue), 0x00) == 0u);
    CHECK(DS_FIELD_R(ds_ptr, DS_ADDR(OSi_ThreadInfo), 0x04) == t2_va);
    CHECK(g_swcb_calls == 1 && g_swcb_cur == t1_va && g_swcb_next == t2_va);
    CHECK(g_cp_save_calls == 1 && g_os_save_calls == 1 && g_cp_rest_calls == 1 && g_os_load_calls == 1);
    CHECK(g_os_load_ctx == t2_va);
}

/* --------------------------------------------------------------------------
 * Test 3: func_02001070, func_0207c438, func_0204f7dc, func_0203c17c
 * -------------------------------------------------------------------------- */
static void test_stubs_and_audited_functions(void) {
    ds_arena_reset();

    /* func_02001070 guard -> func_02001084 */
    g_fir_calls = 0;
    func_02001070(0x021F0000u, 0x021F0000u, 32u, 0x021F0100u, 0x021F0200u);
    CHECK(g_fir_calls == 1 && g_fir_dst == 0x021F0000u && g_fir_len == 32u);

    /* func_0207c438 -0x28 this-adjusting thunk -> func_0207c018 */
    g_thunk_calls = 0;
    func_0207c438(0x021F1028u, 11, 22);
    CHECK(g_thunk_calls == 1 && g_thunk_arg0 == 0x021F1000u && g_thunk_arg1 == 11 && g_thunk_arg2 == 22);

    /* func_0204f7dc: ray from (0, 4.0, 0) dir (0, -1.0, 0) hitting plane y=0 with normal (0, -1.0, 0), d=0 */
    ds_ptr out_va = 0x021F2000u;
    ds_ptr p_va   = 0x021F2020u;
    ds_ptr dir_va = 0x021F2040u;
    ds_ptr pl_va  = 0x021F2060u;
    DS_FIELD_W(s32, p_va, 0, 0);
    DS_FIELD_W(s32, p_va, 4, 0x4000);  /* y = +4.0 */
    DS_FIELD_W(s32, p_va, 8, 0);
    DS_FIELD_W(s32, dir_va, 0, 0);
    DS_FIELD_W(s32, dir_va, 4, -0x1000); /* dy = -1.0 */
    DS_FIELD_W(s32, dir_va, 8, 0);
    DS_FIELD_W(s32, pl_va, 0, 0);        /* d = 0 */
    DS_FIELD_W(s32, pl_va, 4, 0);        /* n.x = 0 */
    DS_FIELD_W(s32, pl_va, 8, -0x1000);  /* n.y = -1.0 (negative normal!) */
    DS_FIELD_W(s32, pl_va, 12, 0);       /* n.z = 0 */
    /* dist = dot(n, p) + d = -4.0 < 0 -> side = 1.
     * ex=0, ey = fx_mul(-0x1000, 0x80) = -0x80, ez=0.
     * flag=0 -> flag^side = 1 -> hit - e = (0, 0 - (-0x80), 0) = (0, +0x80, 0). */
    func_0204f7dc(out_va, p_va, dir_va, pl_va, 0u);
    CHECK(DS_FIELD_R(s32, out_va, 0) == 0);
    CHECK(DS_FIELD_R(s32, out_va, 4) == 0x80);
    CHECK(DS_FIELD_R(s32, out_va, 8) == 0);
    /* flag=1 -> flag^side = 0 -> hit + e = (0, -0x80, 0). */
    func_0204f7dc(out_va, p_va, dir_va, pl_va, 1u);
    CHECK(DS_FIELD_R(s32, out_va, 4) == -0x80);

    /* func_0203c17c: STATE_1 with grab target -> try_grab transitions to STATE_5 + clears f194 mask */
    ds_ptr vtbl_va  = 0x021F3000u;
    ds_ptr owner_va = 0x021F3100u;
    ds_ptr ctrl_va  = 0x021F3200u;
    ds_ptr self_va  = 0x021F4000u;
    ds_ptr grab_va  = 0x021F5000u;

    ds_register_fn(0x020A2024u, (void *)mock_ent_action);
    ds_register_fn(0x020A202Cu, (void *)mock_ent_interact);
    ds_register_fn(0x020A2044u, (void *)mock_ent_unk44);
    DS_FIELD_W(ds_ptr, vtbl_va, 0x24, 0x020A2024u);
    DS_FIELD_W(ds_ptr, vtbl_va, 0x2C, 0x020A202Cu);
    DS_FIELD_W(ds_ptr, vtbl_va, 0x44, 0x020A2044u);

    DS_FIELD_W(ds_ptr, owner_va, 0x10, ctrl_va);
    DS_FIELD_W(s32, ctrl_va, 0x00, 1); /* STATE_1 */
    DS_FIELD_W(ds_ptr, ctrl_va, 0x08, self_va);
    DS_FIELD_W(ds_ptr, self_va, 0x00, vtbl_va);
    DS_FIELD_W(ds_ptr, self_va, 0x6ac, grab_va);
    DS_FIELD_W(ds_ptr, grab_va, 0x00, vtbl_va);
    DS_FIELD_W(u16, grab_va, 0x00c, 4u);     /* kind = 4 */
    DS_FIELD_W(u16, grab_va, 0x212, 0x129u); /* type = 0x129 */
    DS_FIELD_W(u32, grab_va, 0x194, 0xFFFFFFFFu);

    g_ent_action_calls = g_ent_interact_calls = g_ent_unk44_calls = g_pad_update_calls = 0;
    func_0203c17c(owner_va);
    CHECK(DS_FIELD_R(s32, ctrl_va, 0x00) == 5); /* transitioned to STATE_5 */
    CHECK(DS_FIELD_R(ds_ptr, ctrl_va, 0x14) == grab_va);
    CHECK(DS_FIELD_R(ds_ptr, self_va, 0x6ac) == 0u);
    CHECK(DS_FIELD_R(u32, grab_va, 0x194) == 0xfebff8ffu);
    CHECK(g_ent_action_calls == 1 && g_ent_last_action == 0xe3);
    CHECK(g_pad_update_calls == 1);

    /* Next tick in STATE_5 with self->hit = 1 -> transitions to STATE_6, drops carried, calls interact/unk44/action */
    DS_FIELD_W(u8, self_va, 0x6be, 1u);
    func_0203c17c(owner_va);
    CHECK(DS_FIELD_R(s32, ctrl_va, 0x00) == 6);
    CHECK(DS_FIELD_R(ds_ptr, ctrl_va, 0x14) == 0u);
    CHECK((DS_FIELD_R(u32, grab_va, 0x008) & 2u) == 2u);
    CHECK(DS_FIELD_R(u8, self_va, 0x6be) == 0u);
    CHECK(g_ent_unk44_calls == 1 && g_ent_interact_calls == 1 && g_ent_last_action == 0xe0);
}

int main(void) {
    ds_arena_init();
    test_func_01ff8000_vectors();
    test_irq_and_thread_switch();
    test_stubs_and_audited_functions();
    ds_arena_shutdown();
    printf("ALL M2 TESTS PASSED (%d assertions)\n", g_asserts);
    return 0;
}
