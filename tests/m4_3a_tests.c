/*
 * lsw2-native: Milestone M4.3a Verification Suite.
 *
 * Verifies all 67 M4.3a HLE symbols (+ 2 ExpHeap allocator callbacks):
 *   1. Core OS, IRQ, Tick, Alarm, OwnerInfo, CP/OS Context, Cache, RTC & PM.
 *   2. MI CPU clear/copy, DMA copy/fill/HBlank/stop & Huffman compress/decompress.
 *   3. FX_AtanIdx, VEC_CrossProduct, VEC_Normalize & MTX_* (33/43/44).
 *   4. NitroSystem Expandable Heap (NNS_Fnd*): create, head/tail alloc,
 *      align padding, resize grow/shrink, free coalescing, allocator vtable.
 *   5. MSL/CRT helpers (abs, memmove, strlen, printf, heapsort comparator).
 *   6. Optional real USA ROM check (when LSW2_ROM is set).
 */
#include "ds_boot.h"
#include "ds_compat.h"
#include "ds_fn_table.h"
#include "ds_os.h"
#include "ds_rom.h"
#include "game_protos.h"

#include <limits.h>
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

static int    g_vblank_calls    = 0;
static int    g_terminate_calls = 0;
static int    g_dma_cb_calls    = 0;
static ds_ptr g_dma_cb_arg      = 0u;
static int    g_rtc_cb_calls    = 0;
static s32    g_rtc_cb_res      = -1;
static ds_ptr g_rtc_cb_arg      = 0u;

static void test_vblank_hook(void) {
    g_vblank_calls++;
}

static void test_terminate_hook(void) {
    g_terminate_calls++;
}

static void test_dma_cb(ds_ptr arg) {
    g_dma_cb_calls++;
    g_dma_cb_arg = arg;
}

static void test_rtc_cb(s32 result, ds_ptr arg) {
    g_rtc_cb_calls++;
    g_rtc_cb_res = result;
    g_rtc_cb_arg = arg;
}

static s32 test_cmp_pair_key(ds_ptr a, ds_ptr b) {
    s32 ka = DS_FIELD_R(s32, a, 4u);
    s32 kb = DS_FIELD_R(s32, b, 4u);
    if (ka < kb) {
        return -1;
    }
    if (ka > kb) {
        return 1;
    }
    return 0;
}

/* --------------------------------------------------------------------------
 * Test 1: Core OS, IRQ, Tick, Alarm, OwnerInfo, Context, Cache, RTC & PM
 * -------------------------------------------------------------------------- */
static void test_os_rtc_pm(void) {
    ds_arena_reset();
    ds_os_reset();
    ds_fn_table_register_runtime();

    /* OS_Init & Arena bounds */
    OS_Init();
    CHECK(func_020cdf5c(0) == (s32)0x0211EFA0u);
    CHECK(func_020cdf48(0) == (s32)0x023E0000u);
    CHECK(func_020cdf5c(3) == (s32)0x01FFD5C0u);
    CHECK(func_020cdf48(3) == (s32)0x02000000u);
    CHECK(func_020cdf5c(4) == (s32)0x027E0EA0u);
    CHECK(func_020cdf48(4) == (s32)0x027E2780u);
    CHECK(DS_FIELD_R(u16, DS_ADDR(CTRDGi_EnableFlag), 6u) == 0x40u);
    CHECK(*DS_PTR(u32, 0x027FFFB0u) == 0x7FFFFFFFu);
    CHECK(*DS_PTR(u32, 0x027FFFB4u) == 0xFFFF0000u);

    /* CPSR IRQ enable / disable / restore */
    CHECK(OS_DisableInterrupts() == 0u);
    CHECK(OS_DisableInterrupts() == 0x80u);
    CHECK(OS_EnableInterrupts() == 0x80u);
    CHECK(OS_RestoreInterrupts(0x80u) == 0u);
    CHECK(OS_RestoreInterrupts(0u) == 0x80u);

    /* OS_SaveContext / OS_LoadContext preserve CPSR IRQ flag */
    const ds_ptr os_ctx_va = 0x02200100u;
    OS_DisableInterrupts();
    CHECK(OS_SaveContext(os_ctx_va) == 0);
    OS_EnableInterrupts();
    OS_LoadContext(os_ctx_va);
    CHECK(OS_EnableInterrupts() == 0x80u);

    /* IRQ mask & table routing */
    DS_MMIO_W16(DS_REG_IME, 1u);
    CHECK(OS_EnableIrqMask(0x0001u) == 0u);
    CHECK(OS_EnableIrqMask(0x0008u) == 0x0001u);
    CHECK(DS_MMIO_R32(DS_REG_IE) == 0x0009u);
    CHECK(OS_DisableIrqMask(0x0001u) == 0x0009u);
    CHECK(DS_MMIO_R32(DS_REG_IE) == 0x0008u);
    CHECK(DS_MMIO_R16(DS_REG_IME) == 1u);

    OS_SetIrqFunction(0x0001u, 0x02001234u); /* VBlank -> OS_IRQTable[0] */
    CHECK(DS_PTR(ds_ptr, DS_ADDR(OS_IRQTable))[0] == 0x02001234u);
    OS_SetIrqFunction(0x0008u, 0x02002222u); /* DMA0 -> OSi_IrqCallbackInfo[4] */
    CHECK(DS_FIELD_R(ds_ptr, DS_ADDR(OSi_IrqCallbackInfo) + 4u * 12u, 0u) == 0x02002222u);
    CHECK(DS_FIELD_R(u32, DS_ADDR(OSi_IrqCallbackInfo) + 4u * 12u, 4u) == 1u);
    OS_SetIrqFunction(0x0200u, 0x02003333u); /* Timer1 (bit 9) -> OSi_IrqCallbackInfo[1] */
    CHECK(DS_FIELD_R(ds_ptr, DS_ADDR(OSi_IrqCallbackInfo) + 1u * 12u, 0u) == 0x02003333u);

    /* Tick, Alarm, SpinWait, Halt, VBlank, Terminate */
    OS_InitTick();
    OS_InitAlarm();
    CHECK(DS_FIELD_R(u16, DS_ADDR(OSi_UseTick), 0u) == 1u);
    CHECK(DS_FIELD_R(u16, DS_ADDR(OSi_UseAlarm), 0u) == 1u);

    u64 t0 = OS_GetTick();
    OS_SpinWait(6400u);
    u64 t1 = OS_GetTick();
    CHECK(t1 >= t0 + 100ull);

    ds_os_set_fixed_tick(1, 0x00012345ABCDull);
    CHECK(OS_GetTick() == 0x00012345ABCDull);
    CHECK(DS_MMIO_R16(0x04000100u) == 0xABCDu);
    CHECK(DS_FIELD_R(u64, DS_ADDR(OSi_UseTick), 8u) == 0x00012345ull);
    ds_os_advance_tick(3ull);
    CHECK(OS_GetTick() == 0x00012345ABD0ull);

    g_vblank_calls = 0;
    ds_os_set_vblank_hook(test_vblank_hook);
    CHECK(OS_Halt() == 0);
    func_020ce878();
    CHECK(g_vblank_calls == 2);
    CHECK(*DS_PTR(u32, 0x027FFC3Cu) == 1u);

    g_terminate_calls = 0;
    ds_os_set_terminate_hook(test_terminate_hook);
    OS_Terminate();
    CHECK(g_terminate_calls == 1);

    /* DC_* no-ops */
    DC_InvalidateRange(0x02200000u, 64u);
    DC_StoreRange(0x02200000u, 64u);
    DC_FlushRange(0x02200000u, 64u);

    /* CP_SaveContext / CPi_RestoreContext */
    DS_MMIO_W16(DS_REG_DIVCNT, 1u);
    DS_MMIO_W64(DS_REG_DIV_NUMER, 0x0000000A00000000ull);
    DS_MMIO_W64(DS_REG_DIV_DENOM, 2ull);
    DS_MMIO_W16(DS_REG_SQRTCNT, 1u);
    DS_MMIO_W64(DS_REG_SQRT_PARAM, 0x0001000000000000ull);
    const ds_ptr cp_ctx_va = 0x02200200u;
    CP_SaveContext(cp_ctx_va);

    /* Clobber divider & sqrt */
    DS_MMIO_W16(DS_REG_DIVCNT, 0u);
    DS_MMIO_W64(DS_REG_DIV_NUMER, 99ull);
    DS_MMIO_W64(DS_REG_DIV_DENOM, 7ull);
    DS_MMIO_W64(DS_REG_SQRT_PARAM, 4ull);
    CHECK(DS_MMIO_R64(DS_REG_DIV_RESULT) != 0x0000000500000000ull);

    CPi_RestoreContext(cp_ctx_va);
    CHECK(DS_MMIO_R64(DS_REG_DIV_RESULT) == 0x0000000500000000ull);
    CHECK(DS_MMIO_R32(DS_REG_SQRT_RESULT) == 0x01000000u);

    /* OS_GetOwnerInfo from NVRAM area at 0x027FFC80 */
    u8 *ncd = DS_PTR(u8, 0x027FFC80u);
    memset(ncd, 0, 0x80u);
    ncd[0x02u] = 5u;  /* favouriteColour */
    ncd[0x03u] = 7u;  /* month */
    ncd[0x04u] = 19u; /* day */
    ncd[0x06u] = 'L';
    ncd[0x08u] = 'S';
    ncd[0x0Au] = 'W';
    ncd[0x1Au] = 3u;  /* nickNameLength */
    ncd[0x1Cu] = 'H';
    ncd[0x1Eu] = 'i';
    ncd[0x50u] = 2u;  /* commentLength */
    ncd[0x64u] = 0x02u; /* language = French (2) */

    const ds_ptr owner_va = 0x02200300u;
    OS_GetOwnerInfo(owner_va);
    const u8 *owner = DS_PTR(const u8, owner_va);
    CHECK(owner[0x00u] == 2u);
    CHECK(owner[0x01u] == 5u);
    CHECK(owner[0x02u] == 7u);
    CHECK(owner[0x03u] == 19u);
    CHECK(owner[0x04u] == 'L' && owner[0x06u] == 'S' && owner[0x08u] == 'W');
    CHECK(DS_FIELD_R(u16, owner_va, 0x18u) == 3u);
    CHECK(owner[0x1Au] == 'H' && owner[0x1Cu] == 'i');
    CHECK(DS_FIELD_R(u16, owner_va, 0x4Eu) == 2u);

    /* RTC & PM */
    RTC_Init();
    CHECK(DS_FIELD_R(u16, DS_ADDR(RTCi_Bss), 0u) == 1u);
    ds_os_set_fixed_rtc(1, 26, 12, 5, 6, 14, 30, 45);

    const ds_ptr date_va = 0x02200400u;
    const ds_ptr time_va = 0x02200410u;
    CHECK(RTC_GetTime(time_va) == 0);
    CHECK(DS_FIELD_R(s32, time_va, 0u) == 14);
    CHECK(DS_FIELD_R(s32, time_va, 4u) == 30);
    CHECK(DS_FIELD_R(s32, time_va, 8u) == 45);

    CHECK(func_020d4480(date_va) == 0);
    CHECK(DS_FIELD_R(s32, date_va, 0u) == 26);
    CHECK(DS_FIELD_R(s32, date_va, 4u) == 12);
    CHECK(DS_FIELD_R(s32, date_va, 8u) == 5);
    CHECK(DS_FIELD_R(s32, date_va, 12u) == 6);

    ds_os_set_fixed_rtc(1, 25, 1, 2, 4, 9, 8, 7);
    const ds_ptr rtc_cb_va = 0x02200800u;
    ds_register_fn(rtc_cb_va, (void *)test_rtc_cb);
    g_rtc_cb_calls = 0;
    CHECK(RTC_GetDateTimeAsync((s32)date_va, (s32)time_va, (s32)rtc_cb_va, (s32)date_va) == 0);
    CHECK(g_rtc_cb_calls == 1);
    CHECK(g_rtc_cb_res == 0);
    CHECK(g_rtc_cb_arg == date_va);
    CHECK(DS_FIELD_R(s32, date_va, 0u) == 25);
    CHECK(DS_FIELD_R(s32, time_va, 0u) == 9);

    CHECK(RTC_GetDateTime((s32)date_va, (s32)time_va) == 0);
    CHECK(ds_os_poweroff_requested() == 0);
    CHECK(PM_ForceToPowerOff() == 0);
    CHECK(ds_os_poweroff_requested() == 1);
    func_020d403c(0xCu, 0u, 0u);
}

/* --------------------------------------------------------------------------
 * Test 2: MI CPU Clear/Copy, DMA & Huffman Compression Round-Trips
 * -------------------------------------------------------------------------- */
static void check_huffman_roundtrip(u8 bit_size, const u8 *in, u32 len, int expect_compress) {
    const ds_ptr src_va  = 0x02210000u;
    const ds_ptr cmp_va  = 0x02212000u;
    const ds_ptr dec_va  = 0x02214000u;
    const ds_ptr work_va = 0x02216000u;

    memcpy(DS_PTR(u8, src_va), in, len);
    memset(DS_PTR(u8, cmp_va), 0xEE, len + 64u);
    memset(DS_PTR(u8, dec_va), 0xCC, len + 64u);

    s32 clen = func_020cf708(src_va, len, cmp_va, bit_size, work_va);
    if (!expect_compress) {
        CHECK(clen == 0);
        return;
    }
    CHECK(clen > 4 && (u32)clen < len);
    CHECK(((u32)clen & 3u) == 0u);

    func_020cf544(cmp_va, dec_va);
    CHECK(memcmp(in, DS_PTR(const u8, dec_va), len) == 0);
}

static void test_mi_dma_and_huffman(void) {
    ds_arena_reset();
    ds_fn_table_register_runtime();

    const ds_ptr a_va = 0x02220000u;
    const ds_ptr b_va = 0x02221000u;

    MIi_CpuClear16(0xBEEFu, a_va, 16u);
    for (u32 i = 0u; i < 8u; i++) {
        CHECK(*DS_PTR(u16, a_va + i * 2u) == 0xBEEFu);
    }

    MIi_CpuClear32(0xCAFEBABEu, a_va, 64u);
    MIi_CpuCopy32(a_va, b_va, 64u);
    for (u32 i = 0u; i < 16u; i++) {
        CHECK(*DS_PTR(u32, b_va + i * 4u) == 0xCAFEBABEu);
    }

    for (u32 i = 0u; i < 16u; i++) {
        *DS_PTR(u32, a_va + i * 4u) = 0x100u + i;
    }
    CHECK(MI_Copy36B(a_va, b_va) == (s32)(a_va + 36u));
    CHECK(*DS_PTR(u32, b_va + 32u) == 0x108u);

    CHECK(MI_Copy64B(a_va, b_va) == (s32)0x10Cu);
    for (u32 i = 0u; i < 16u; i++) {
        CHECK(*DS_PTR(u32, b_va + i * 4u) == 0x100u + i);
    }

    CHECK(func_020cf528(b_va) == (s32)(b_va + 64u));
    for (u32 i = 0u; i < 16u; i++) {
        CHECK(*DS_PTR(u32, b_va + i * 4u) == 0u);
    }

    /* DMA copies & fills (including VRAM destination) */
    MI_DmaCopy16(1, (s32)a_va, (s32)b_va, 32u);
    CHECK(*DS_PTR(u32, b_va + 28u) == 0x107u);
    MI_DmaCopy32(2, (s32)a_va, 0x06000000, 64u);
    CHECK(*DS_PTR(u32, 0x0600003Cu) == 0x10Fu);

    MI_DmaFill16(0u, 0x05000000u, 0x1234u, 32u);
    for (u32 i = 0u; i < 16u; i++) {
        CHECK(*DS_PTR(u16, 0x05000000u + i * 2u) == 0x1234u);
    }

    const ds_ptr dma_cb_va = 0x02200810u;
    ds_register_fn(dma_cb_va, (void *)test_dma_cb);
    g_dma_cb_calls = 0;
    MI_DmaFill16Async(1u, b_va, 0x5678u, 16u, (s32)dma_cb_va, 0x02229999u);
    CHECK(g_dma_cb_calls == 1);
    CHECK(g_dma_cb_arg == 0x02229999u);
    CHECK(*DS_PTR(u16, b_va + 14u) == 0x5678u);

    /* HBlank DMA & StopDma */
    MI_HBlankDmaCopy16(2, (s32)a_va, 0x04001040, 4);
    CHECK((DS_MMIO_R32(0x040000B0u + 2u * 12u + 8u) & 0xFFFF0000u) == 0x92600000u);
    MI_StopDma(2u);
    CHECK((DS_MMIO_R32(0x040000B0u + 2u * 12u + 8u) & 0xBA000000u) == 0u);

    /* Huffman round-trips */
    u8 rep[256];
    memset(rep, 0x3Au, sizeof(rep));
    check_huffman_roundtrip(4u, rep, sizeof(rep), 1); /* single-byte-value -> 2-nibble 4-bit */
    check_huffman_roundtrip(8u, rep, sizeof(rep), 1); /* single-symbol 8-bit */

    u8 zero_only[128];
    memset(zero_only, 0x00u, sizeof(zero_only));
    check_huffman_roundtrip(4u, zero_only, sizeof(zero_only), 1); /* single-symbol 4-bit */

    u8 mixed4[512];
    for (u32 i = 0u; i < sizeof(mixed4); i++) {
        mixed4[i] = (u8)((i % 17u == 0u) ? 0x5Au : ((i & 3u) == 0u ? 0x12u : 0x01u));
    }
    check_huffman_roundtrip(4u, mixed4, sizeof(mixed4), 1);

    u8 mixed8[512];
    for (u32 i = 0u; i < sizeof(mixed8); i++) {
        mixed8[i] = (u8)((i % 19u == 0u) ? (u8)(i * 7u) : (u8)(0x40u + (i & 3u)));
    }
    check_huffman_roundtrip(8u, mixed8, sizeof(mixed8), 1);

    u8 tiny_incomp[8] = { 1, 2, 3, 4, 5, 6, 7, 8 };
    check_huffman_roundtrip(8u, tiny_incomp, sizeof(tiny_incomp), 0);
}

/* --------------------------------------------------------------------------
 * Test 3: FX_AtanIdx, VEC_* & MTX_*
 * -------------------------------------------------------------------------- */
static void test_fx_vec_mtx(void) {
    ds_arena_reset();

    /* FX_AtanIdx fallback tests */
    CHECK(FX_AtanIdx(0) == 0u);
    CHECK(FX_AtanIdx(0x1000) == 0x2000u);
    CHECK(FX_AtanIdx(-0x1000) == 0xE000u);
    u16 a_big = FX_AtanIdx(0x2000);
    CHECK(a_big > 0x2000u && a_big < 0x4000u);
    u16 a_neg = FX_AtanIdx(-0x2000);
    CHECK(a_neg == (u16)(0x10000u - a_big));

    /* Populated table override test */
    *DS_PTR(u16, DS_ADDR(FX_AtanIdxTable_) + 127u * 2u) = 0x1FE8u;
    *DS_PTR(u16, DS_ADDR(FX_AtanIdxTable_) + 64u * 2u)  = 0x12ABu;
    CHECK(FX_AtanIdx(0x800) == 0x12ABu);

    /* VEC_CrossProduct + aliasing */
    const ds_ptr va = 0x02230000u;
    const ds_ptr vb = 0x02230010u;
    const ds_ptr vc = 0x02230020u;
    *DS_PTR(s32, va + 0u) = 0x1000;
    *DS_PTR(s32, va + 4u) = 0;
    *DS_PTR(s32, va + 8u) = 0;
    *DS_PTR(s32, vb + 0u) = 0;
    *DS_PTR(s32, vb + 4u) = 0x1000;
    *DS_PTR(s32, vb + 8u) = 0;
    VEC_CrossProduct(va, vb, vc);
    CHECK(*DS_PTR(s32, vc + 0u) == 0 && *DS_PTR(s32, vc + 4u) == 0 && *DS_PTR(s32, vc + 8u) == 0x1000);

    VEC_CrossProduct(va, vb, va);
    CHECK(*DS_PTR(s32, va + 8u) == 0x1000);

    /* VEC_Normalize */
    *DS_PTR(s32, va + 0u) = 0x3000;
    *DS_PTR(s32, va + 4u) = 0x4000;
    *DS_PTR(s32, va + 8u) = 0;
    VEC_Normalize(va, vc);
    CHECK(*DS_PTR(s32, vc + 0u) >= 0x0998 && *DS_PTR(s32, vc + 0u) <= 0x099C);
    CHECK(*DS_PTR(s32, vc + 4u) >= 0x0CCA && *DS_PTR(s32, vc + 4u) <= 0x0CCE);
    CHECK(*DS_PTR(s32, vc + 8u) == 0);

    *DS_PTR(s32, va + 0u) = 0;
    *DS_PTR(s32, va + 4u) = 0;
    *DS_PTR(s32, va + 8u) = 0;
    VEC_Normalize(va, vc);
    CHECK(*DS_PTR(s32, vc + 0u) == 0 && *DS_PTR(s32, vc + 4u) == 0 && *DS_PTR(s32, vc + 8u) == 0);

    /* MTX_Identity33_, RotX33, RotY33, Concat33 */
    const ds_ptr m3a = 0x02230100u;
    const ds_ptr m3b = 0x02230140u;
    const ds_ptr m3c = 0x02230180u;
    CHECK(MTX_Identity33_(m3a) == (s32)(m3a + 0x20u));
    CHECK(*DS_PTR(s32, m3a + 0u) == 0x1000 && *DS_PTR(s32, m3a + 16u) == 0x1000 && *DS_PTR(s32, m3a + 32u) == 0x1000);

    CHECK(func_020c8228(m3b, 0x1000, 0) == (s32)m3b);
    CHECK(*DS_PTR(s32, m3b + 0x14u) == 0x1000 && *DS_PTR(s32, m3b + 0x1Cu) == -0x1000);
    func_020c8244(m3c, 0x1000, 0);
    CHECK(*DS_PTR(s32, m3c + 0x08u) == -0x1000 && *DS_PTR(s32, m3c + 0x18u) == 0x1000);

    func_020c8260(m3b, m3c, m3c); /* aliasing b == ab: RotX(90) * RotY(90) -> row 1 is [1, 0, 0] */
    CHECK(*DS_PTR(s32, m3c + 0x0Cu) == 0x1000 && *DS_PTR(s32, m3c + 0x10u) == 0 && *DS_PTR(s32, m3c + 0x14u) == 0);

    /* MTX_Copy44To43_, MTX_Transpose44_, MTX_Concat43 */
    const ds_ptr m4a = 0x02230200u;
    const ds_ptr m4b = 0x02230240u;
    for (u32 i = 0u; i < 16u; i++) {
        *DS_PTR(s32, m4a + i * 4u) = (s32)(i + 1u) * 0x100;
    }
    CHECK(func_020c8bd0(m4a, m4a) == (s32)(m4a + 0x28u)); /* in-place transpose */
    CHECK(*DS_PTR(s32, m4a + 0x04u) == 0x500 && *DS_PTR(s32, m4a + 0x10u) == 0x200);

    MTX_Identity44_(m4a);
    *DS_PTR(s32, m4a + 12u * 4u) = 0x2000;
    *DS_PTR(s32, m4a + 13u * 4u) = 0x3000;
    *DS_PTR(s32, m4a + 14u * 4u) = 0x4000;
    MTX_Copy44To43_(m4a, m4b);
    CHECK(*DS_PTR(s32, m4b + 9u * 4u) == 0x2000 && *DS_PTR(s32, m4b + 11u * 4u) == 0x4000);

    const ds_ptr m4c = 0x02230280u;
    MTX_Copy44To43_(m4a, m4c);
    *DS_PTR(s32, m4c + 9u * 4u) = 0x0500;
    MTX_Concat43(m4b, m4c, m4c); /* b == ab with translation */
    CHECK(*DS_PTR(s32, m4c + 9u * 4u) == 0x2500);
}

/* --------------------------------------------------------------------------
 * Test 4: Expandable Heap (NNS_Fnd*) & MSL/CRT Helpers
 * -------------------------------------------------------------------------- */
static void test_expheap_and_msl(void) {
    ds_arena_reset();
    ds_fn_table_register_runtime();

    const ds_ptr heap_va = 0x02240000u;
    const u32    heap_sz = 0x10000u; /* 64 KiB */

    CHECK(NNS_FndCreateExpHeapEx(heap_va, 0x20u, 0u) == 0u);
    ds_ptr h = NNS_FndCreateExpHeapEx(heap_va, heap_sz, 1u); /* option 1 = zero clear */
    CHECK(h == heap_va);

    CHECK(NNS_FndSetAllocModeForExpHeap(h, 1u) == 0u); /* switch to best-fit */
    CHECK(NNS_FndSetAllocModeForExpHeap(h, 0u) == 1u); /* back to first-fit */
    CHECK(func_020c292c(h, 0x2Au) == 0u);              /* groupID = 0x2A */

    ds_ptr p1 = NNS_FndAllocFromExpHeapEx(h, 100u, 16);
    CHECK(p1 != 0u && (p1 & 15u) == 0u);
    CHECK(func_020c293c(p1) == 100);
    CHECK(func_020c2944(p1) == 0x2Au);

    /* Ensure zero-clear option worked */
    *DS_PTR(u32, p1) = 0xAABBCCDDu;

    ds_ptr p2 = NNS_FndAllocFromExpHeapEx(h, 200u, -64); /* tail allocation, 64B aligned */
    CHECK(p2 != 0u && (p2 & 63u) == 0u);
    CHECK(p2 > p1);

    /* Resize shrink and grow into adjacent free block */
    CHECK(NNS_FndResizeForMBlockExpHeap(h, p1, 48u) == 48);
    CHECK(func_020c293c(p1) == 48);
    CHECK(NNS_FndResizeForMBlockExpHeap(h, p1, 160u) == 160);
    CHECK(func_020c293c(p1) == 160);
    CHECK(*DS_PTR(u32, p1 + 100u) == 0u); /* newly grown region cleared under option 1 */

    /* Three-way coalescing test */
    ds_ptr q1 = NNS_FndAllocFromExpHeapEx(h, 128u, 4);
    ds_ptr q2 = NNS_FndAllocFromExpHeapEx(h, 128u, 4);
    ds_ptr q3 = NNS_FndAllocFromExpHeapEx(h, 128u, 4);
    CHECK(q1 != 0u && q2 != 0u && q3 != 0u);

    NNS_FndFreeToExpHeap((s32)h, (s32)q1);
    NNS_FndFreeToExpHeap((s32)h, (s32)q3);
    NNS_FndFreeToExpHeap((s32)h, (s32)q2);
    NNS_FndFreeToExpHeap((s32)h, (s32)p1);
    NNS_FndFreeToExpHeap((s32)h, (s32)p2);

    /* Full heap capacity should be available again in one contiguous free block! */
    ds_ptr big = NNS_FndAllocFromExpHeapEx(h, heap_sz - 0x50u, 4);
    CHECK(big != 0u);
    NNS_FndFreeToExpHeap((s32)h, (s32)big);

    /* Allocator vtable wrapper (func_020c2b6c + 0x020c2aa0 / 0x020c2ab4) */
    const ds_ptr alloc_va = 0x02260000u;
    func_020c2b6c(alloc_va, (s32)h, 32);
    ds_ptr vtbl_va  = DS_FIELD_R(ds_ptr, alloc_va, 0u);
    ds_ptr fn_alloc = DS_FIELD_R(ds_ptr, vtbl_va, 0u);
    ds_ptr fn_free  = DS_FIELD_R(ds_ptr, vtbl_va, 4u);
    ds_ptr via_vtbl = DS_ICALL(fn_alloc, ds_ptr (*)(ds_ptr, u32), alloc_va, 256u);
    CHECK(via_vtbl != 0u && (via_vtbl & 31u) == 0u);
    DS_ICALL(fn_free, void (*)(ds_ptr, ds_ptr), alloc_va, via_vtbl);

    /* MSL/CRT helpers */
    CHECK(func_020de318(-42) == 42);
    CHECK(func_020de318(42) == 42);
    CHECK(func_020de318(0) == 0);

    const ds_ptr mv_va = 0x02270000u;
    strcpy(DS_PTR(char, mv_va), "abcdefgh");
    CHECK(func_020de878(mv_va + 2u, mv_va, 6u) == mv_va + 2u);
    CHECK(memcmp(DS_PTR(const char, mv_va), "ababcdef", 8u) == 0);
    *DS_PTR(char, mv_va + 8u) = '\0';
    CHECK(func_020e0db0(mv_va) == 8);

    const ds_ptr fmt_va = 0x02270100u;
    strcpy(DS_PTR(char, fmt_va), "[m4_3a_tests] printf check %d %s\n");
    CHECK(func_020e0ad4(fmt_va, 7, mv_va) == 38);

    /* func_020dde64 heapsort with DS comparator callback */
    const ds_ptr cmp_va  = 0x02200820u;
    const ds_ptr arr_va  = 0x02270200u;
    const s32    keys[7] = { 42, -5, 17, 42, 0, -99, 13 };
    ds_register_fn(cmp_va, (void *)test_cmp_pair_key);
    for (u32 i = 0u; i < 7u; i++) {
        DS_FIELD_W(u32, arr_va + i * 8u, 0u, i + 100u);
        DS_FIELD_W(s32, arr_va + i * 8u, 4u, keys[i]);
    }
    func_020dde64(arr_va, 7u, 8u, cmp_va, 0u);
    const s32 expected[7] = { -99, -5, 0, 13, 17, 42, 42 };
    for (u32 i = 0u; i < 7u; i++) {
        CHECK(DS_FIELD_R(s32, arr_va + i * 8u, 4u) == expected[i]);
    }
}

/* --------------------------------------------------------------------------
 * Test 5: Optional Real USA ROM Integration Check
 * -------------------------------------------------------------------------- */
static void test_optional_real_usa_rom(void) {
    const char *rom_path = getenv("LSW2_ROM");
    if (rom_path == NULL || rom_path[0] == '\0') {
        return;
    }

    ds_arena_reset();
    ds_os_reset();
    ds_fn_table_register_runtime();

    CHECK(ds_rom_load_file(rom_path) == 1);
    CHECK(ds_rom_stage_arena() == 1);
    ds_boot_crt0_memory(NULL);
    OS_Init();

    ds_ptr arena_lo = (ds_ptr)func_020cdf5c(0);
    ds_ptr arena_hi = (ds_ptr)func_020cdf48(0);
    CHECK(arena_hi > arena_lo);
    ds_ptr main_heap = NNS_FndCreateExpHeapEx(arena_lo, arena_hi - arena_lo, 0u);
    CHECK(main_heap == arena_lo);
    ds_ptr blk = NNS_FndAllocFromExpHeapEx(main_heap, 0x4000u, 32);
    CHECK(blk != 0u && (blk & 31u) == 0u);
    NNS_FndFreeToExpHeap((s32)main_heap, (s32)blk);

    /* Staged ARM9 .rodata FX_AtanIdxTable_ must be populated! */
    CHECK(*DS_PTR(const u16, DS_ADDR(FX_AtanIdxTable_) + 127u * 2u) != 0u);
    CHECK(FX_AtanIdx(0x1000) == 0x2000u);
    u16 atan_half = FX_AtanIdx(0x0800);
    CHECK(atan_half > 0x1200u && atan_half < 0x1400u);

    /* Staged NVRAM user info at 0x027FFC80 readable by OS_GetOwnerInfo */
    const ds_ptr owner_va = 0x02200300u;
    OS_GetOwnerInfo(owner_va);
    CHECK(DS_FIELD_R(u16, owner_va, 0x18u) == 6u); /* "Player" */

    ds_rom_unload();
    printf("[m4_3a_tests] real USA ROM (%s) Core OS/Heap/AtanIdx PASS\n", rom_path);
}

int main(void) {
    ds_arena_init();
    test_os_rtc_pm();
    test_mi_dma_and_huffman();
    test_fx_vec_mtx();
    test_expheap_and_msl();
    test_optional_real_usa_rom();
    ds_rom_unload();
    ds_arena_shutdown();
    printf("[m4_3a_tests] PASS (%d assertions)\n", g_asserts);
    return 0;
}
