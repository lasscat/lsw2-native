/*
 * lsw2-native: Native ARM9 CRT0 Boot Contract Verification Suite (Entry 0x02000800).
 *
 * Verifies:
 *   1. Exact 32-bit IME store (0x04000000 -> 0x04000208) with 1-bit NDS hardware
 *      latch semantics and native OS_IrqHandler (func_01ffd2c8) gating.
 *   2. Pure C11 backward LZ77 decompressor (func_02000950 / MIi_UncompressBackward):
 *      null no-op, literals, overlapping/non-overlapping backreferences, mid-byte stop.
 *   3. Checkpoint B0 & B1 boot contract using a synthetic test fixture for the
 *      inferred 24-byte autoload table at 0x02107220 (explicitly not ROM-verified):
 *      DTCM/palette/OAM fills, autoload strictly before Main BSS clear, system-page
 *      0x027FFF9C clear, DTCM 0x027E3FFC = 0x01FFD2C8, virtual CPU/SP state, exact
 *      call ordering, ARM9_CTOR_START static-initializer walk, and ds_main return
 *      handling.
 *   4. End-to-end compressed BuildInfo+0x14 boot staging autoload payload in place.
 */
#include "ds_boot.h"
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
 * Minimal mocks for func_01ffd2c8 callee and boot trace instrumentation
 * -------------------------------------------------------------------------- */
static int g_thread_switch_calls = 0;
void func_01ffd324(void) {
    g_thread_switch_calls += 1;
}

static int g_irq_handler_calls = 0;
static void mock_vblank_irq(void) {
    g_irq_handler_calls += 1;
}

/* Ordered event log for exact CRT0 call-sequence verification. */
enum {
    EV_AUTOLOAD_CB = 1,
    EV_B0          = 2,
    EV_PRE_SDK     = 3,
    EV_SDK_INIT    = 4,
    EV_CTOR_0      = 5,
    EV_CTOR_1      = 6,
    EV_CTOR_2      = 7,
    EV_B1          = 8,
    EV_MAIN        = 9
};

static int g_events[32];
static int g_event_count = 0;

static void record_event(int ev) {
    CHECK(g_event_count < 32);
    g_events[g_event_count++] = ev;
}

/* --------------------------------------------------------------------------
 * Test 1: Exact 32-bit IME hardware semantics + native func_01ffd2c8 gate
 * -------------------------------------------------------------------------- */
static void test_ime_32bit_and_irq_gate(void) {
    ds_arena_reset();
    g_irq_handler_calls   = 0;
    g_thread_switch_calls = 0;

    ds_ptr vblank_va = 0x0205D1A0u;
    ds_register_fn(vblank_va, (void *)mock_vblank_irq);
    DS_PTR(ds_ptr, DS_ADDR(OS_IRQTable))[0] = vblank_va;

    /* Pre-seed IME = 1, then execute Entry's exact 32-bit store of 0x04000000. */
    DS_MMIO_W16(DS_REG_IME, 1u);
    CHECK(DS_MMIO_R32(DS_REG_IME) == 1u);

    DS_MMIO_W32(DS_REG_IME, DS_BOOT_IME_CLEAR_WORD);
    CHECK(DS_MMIO_R32(DS_REG_IME) == 0u);
    CHECK(DS_MMIO_R16(DS_REG_IME) == 0u);
    CHECK(DS_MMIO_R16(DS_REG_IME + 2u) == 0u);

    /* Pending VBlank IRQ must NOT dispatch when IME == 0. */
    DS_MMIO_W32(DS_REG_IE, 1u);
    DS_MMIO_W32(DS_REG_IF, 1u);
    func_01ffd2c8();
    CHECK(g_irq_handler_calls == 0);
    CHECK(g_thread_switch_calls == 0);

    /* High-halfword write must not corrupt IME or leak into 32-bit read. */
    DS_MMIO_W16(DS_REG_IME + 2u, 0x0400u);
    CHECK(DS_MMIO_R32(DS_REG_IME) == 0u);
    func_01ffd2c8();
    CHECK(g_irq_handler_calls == 0);

    /* Enabling IME via 16-bit store (as main.c does) allows dispatch. */
    DS_MMIO_W16(DS_REG_IME, 1u);
    CHECK(DS_MMIO_R32(DS_REG_IME) == 1u);
    func_01ffd2c8();
    CHECK(g_irq_handler_calls == 1);
    CHECK(g_thread_switch_calls == 1);

    /* Disabling IME via 16-bit store cleanly returns 0 on 32-bit read. */
    DS_MMIO_W16(DS_REG_IME, 0u);
    CHECK(DS_MMIO_R32(DS_REG_IME) == 0u);
    DS_MMIO_W32(DS_REG_IF, 1u);
    func_01ffd2c8();
    CHECK(g_irq_handler_calls == 1);
}

/* --------------------------------------------------------------------------
 * Test 2: Backward LZ77 decompressor (func_02000950 / MIi_UncompressBackward)
 * -------------------------------------------------------------------------- */
static void test_blz_uncompress_backward(void) {
    ds_arena_reset();

    /* Null argument is a strict no-op. */
    *DS_PTR(u32, 0x02120000u) = 0xDEADBEEFu;
    ds_boot_uncompress_backward(0u);
    CHECK(*DS_PTR(u32, 0x02120000u) == 0xDEADBEEFu);

    /*
     * Construct a backward BLZ payload that expands in place to 16 bytes:
     *   "AAAABCDEBCDE1234"
     * Reading backward from dst_end (index 16 down to 0):
     *   - Flag byte 1 (bits 7..0 = 0b00001000 = 0x08):
     *     bit7=0: literal '4' (dst=15)
     *     bit6=0: literal '3' (dst=14)
     *     bit5=0: literal '2' (dst=13)
     *     bit4=0: literal '1' (dst=12)
     *     bit3=1: backref len=4 (hi nibble=1), disp=1 -> copies dst+3 from old dst
     *             Wait: at dst=12 we want "BCDE" at [8..11] first as literals, then
     *             backref for [4..7] copying [8..11]! Let's do that cleanly:
     *
     * Target 16 bytes: [0..3]="AAAA", [4..7]="BCDE", [8..11]="BCDE", [12..15]="1234".
     * Backward stream emitted from end toward start:
     *   Flag1 = 0b00000000 (0x00): 8 literals -> '4','3','2','1','E','D','C','B'
     *     fills dst[15..8] = "BCDE1234", leaves dst = 8.
     *   Flag2 = 0b10100000 (0xA0):
     *     bit7=1: backref len=4 (nibble=1), disp=1 (copies from dst_after + 4 = dst_before + 3):
     *             at dst=8: reads [8+3]=dst[11]='E' -> dst[7]='E',
     *                       reads [7+3]=dst[10]='D' -> dst[6]='D',
     *                       reads [6+3]=dst[9] ='C' -> dst[5]='C',
     *                       reads [5+3]=dst[8] ='B' -> dst[4]='B'. Now dst = 4.
     *     bit6=0: literal 'A' -> dst[3] = 'A'. Now dst = 3.
     *     bit5=1: overlapping backref len=3 (nibble=0), disp=-2? Wait: min BLZ disp is 0
     *             which copies from dst_after + 3 (min match distance = 3 bytes!).
     *             So use target [0..2]="BCD", [3..5]="BCD" or 3 literals + overlap dist=3!
     *
     * Let's build a clean 16-byte target testing BOTH non-overlapping (dist=4) and
     * overlapping (dist=3, repeating "XYZ") backreferences plus mid-flag-byte stop:
     *   Target (16 bytes): "XYZXYZXY" + "BCDE" + "1234"
     *   Wait, check indices:
     *     [12..15] = "1234"  (4 literals)
     *     [8..11]  = "BCDE"  (4 literals)
     *     [4..7]   = "BCDE"  (backref: len=4 => nibble=1, dist=4 => disp=1: hi=0x10, lo=0x01)
     *     [0..3]   = "ABCD"? Better: let's make [1..3]="XYZ" (3 literals -> "XYZ") and
     *                actually test overlapping dist=3 on 6 bytes:
     *   Target (19 bytes):
     *     [0..8]   = "XYZXYZXYZ" (9 bytes: [6..8]="XYZ" literals, then [0..5] backref len=6, dist=3 -> disp=0!)
     *     [9..12]  = "BCDE"      (4 bytes: backref len=4, dist=4 -> disp=1!)
     *     [13..16] = "BCDE"      (4 literals)
     *     [17..18] = "12"        (2 literals)
     *   Verify overlapping backref at dst=6 (dst[6..8]="XYZ"):
     *     len=6 (hi nibble=3), disp=0 (dist=3 => reads dst + 2 before dec):
     *       k=0: reads [6+2]=[8]='Z' -> dst[5]='Z'
     *       k=1: reads [5+2]=[7]='Y' -> dst[4]='Y'
     *       k=2: reads [4+2]=[6]='X' -> dst[3]='X'
     *       k=3: reads [3+2]=[5]='Z' -> dst[2]='Z'  (overlapped!)
     *       k=4: reads [2+2]=[4]='Y' -> dst[1]='Y'  (overlapped!)
     *       k=5: reads [1+2]=[3]='X' -> dst[0]='X'  (overlapped!)
     *   EXACT!
     */
    /* Backward-ordered stream bytes (stored low-to-high; decompressor reads high-to-low):
     * Execution order (reading from end):
     *   Flag1 = 0x02 (0b00000010):
     *     bit7=0 '2', bit6=0 '1', bit5=0 'E', bit4=0 'D', bit3=0 'C', bit2=0 'B',
     *     bit1=1 backref(len=4 -> hi=0x10, lo=0x01),
     *     bit0=0 'Z'
     *   Flag2 = 0x20 (0b00100000):
     *     bit7=0 'Y', bit6=0 'X',
     *     bit5=1 backref(len=14 -> hi=0xB0, lo=0x00, overlapping dist=3),
     *     stops immediately because src == stop (mid-flag-byte exit)!
     */
    ds_ptr base     = 0x02120000u;
    ds_ptr stop_va  = base + 9u; /* 9 untouched prefix bytes before compressed block */
    const char *expected27   = "YZXYZXYZXYZXYZXYZBCDEBCDE12";
    const u8 stream27_exec[] = {
        0x02u, '2', '1', 'E', 'D', 'C', 'B', 0x10u, 0x01u, 'Z',
        0x20u, 'Y', 'X', 0xB0u, 0x00u /* len = 11 + 3 = 14, disp = 0 (dist = 3) */
    };
    const u32 s27_len = (u32)sizeof(stream27_exec); /* 15 bytes */
    ds_ptr comp_end   = stop_va + s27_len + 8u;     /* 23 bytes total compressed */
    u32 extra         = 27u - (s27_len + 8u);       /* 4 bytes */
    u32 sizes_word    = (8u << 24) | (s27_len + 8u);

    /* Prefix sentinel bytes before stop_va must remain untouched. */
    memcpy(DS_PTR(u8, base), "PREFIX999", 9);
    for (u32 i = 0u; i < s27_len; i++) {
        *DS_PTR(u8, stop_va + (s27_len - 1u - i)) = stream27_exec[i];
    }
    *DS_PTR(u32, comp_end - 8u) = sizes_word;
    *DS_PTR(u32, comp_end - 4u) = extra;

    /* Guard byte right after decompressed output must remain untouched. */
    *DS_PTR(u8, stop_va + 27u) = 0x5Au;

    ds_boot_uncompress_backward(comp_end);

    CHECK(memcmp(DS_PTR(u8, base), "PREFIX999", 9) == 0);
    CHECK(memcmp(DS_PTR(u8, stop_va), expected27, 27) == 0);
    CHECK(*DS_PTR(u8, stop_va + 27u) == 0x5Au);
}

/* --------------------------------------------------------------------------
 * Test 3: Full Checkpoint B0 & B1 Boot Contract + Call Order + Return Trap
 * -------------------------------------------------------------------------- */
static void hook_autoload_cb(void) {
    record_event(EV_AUTOLOAD_CB);
    AutoloadCallback();
}

static void hook_b0_check(const DsBootCpuState *cpu) {
    record_event(EV_B0);

    /* Virtual CPU / CP15 / banked stack state at B0. */
    CHECK(cpu->cpsr == DS_BOOT_CPSR_SYSTEM);
    CHECK(cpu->cp15_ctrl == 0x0005707Du);
    CHECK(cpu->cp15_dtcm_base == DS_DTCM_BASE);
    CHECK(cpu->sp_svc == DS_BOOT_SP_SVC);
    CHECK(cpu->sp_irq == DS_BOOT_SP_IRQ);
    CHECK(cpu->sp_sys == DS_BOOT_SP_SYS_PRE_MAIN);
    CHECK(cpu->lr == 0u);

    /* IME == 0 (32-bit read). */
    CHECK(DS_MMIO_R32(DS_REG_IME) == 0u);

    /* ITCM autoload copied 0x55C0 bytes; remainder up to 0x8000 is zero. */
    CHECK(*DS_PTR(u32, 0x01FF8000u) == 0xA1000000u);
    CHECK(*DS_PTR(u32, 0x01FFD5BCu) == (0xA1000000u + (0x55BCu / 4u)));
    CHECK(*DS_PTR(u32, 0x01FFD5C0u) == 0u);

    /* DTCM autoload copied 0x2A0 bytes, zeroed 0xC00 bss + rest, wrote 0x01FFD2C8 at 0x027E3FFC. */
    CHECK(*DS_PTR(u32, 0x027E0000u) == 0xB2000000u);
    CHECK(*DS_PTR(u32, 0x027E029Cu) == (0xB2000000u + (0x29Cu / 4u)));
    for (ds_ptr a = 0x027E02A0u; a < 0x027E3FFCu; a += 4u) {
        CHECK(*DS_PTR(u32, a) == 0u);
    }
    CHECK(*DS_PTR(ds_ptr, DS_BOOT_IRQ_VECTOR_ADDR) == DS_ADDR(func_01ffd2c8));

    /* Main BSS [0x021019C0, 0x0211EFA0) was zeroed AFTER autoload consumed source blobs & table. */
    CHECK(*DS_PTR(u32, 0x021019C0u) == 0u);
    CHECK(*DS_PTR(u32, 0x02107220u) == 0u);
    CHECK(*DS_PTR(u32, 0x02107234u) == 0u);
    CHECK(*DS_PTR(u32, 0x0211EF9Cu) == 0u);
    /* Guard word immediately past BSS end must remain untouched. */
    CHECK(*DS_PTR(u32, 0x0211EFA0u) == 0xCAFE1234u);

    /* Main Palette [0x05000000, 0x05000400) = 0; sub-palette untouched. */
    for (ds_ptr a = DS_PAL_BASE; a < DS_PAL_BASE + 0x400u; a += 4u) {
        CHECK(*DS_PTR(u32, a) == 0u);
    }
    CHECK(*DS_PTR(u32, DS_PAL_BASE + 0x400u) == 0x55667788u);

    /* Main OAM [0x07000000, 0x07000400) = 0x00000200; sub-OAM untouched. */
    for (ds_ptr a = DS_OAM_BASE; a < DS_OAM_BASE + 0x400u; a += 4u) {
        CHECK(*DS_PTR(u32, a) == DS_BOOT_OAM_DISABLE_WORD);
    }
    CHECK(*DS_PTR(u32, DS_OAM_BASE + 0x400u) == 0x99AABBCCu);

    /* System-page 0x027FFF9C cleared to 0; neighbors untouched. */
    CHECK(*DS_PTR(u32, 0x027FFF98u) == 0x11223344u);
    CHECK(*DS_PTR(u32, DS_BOOT_SYS_CLEAR_ADDR) == 0u);
    CHECK(*DS_PTR(u32, 0x027FFFA0u) == 0x55667788u);
}

static void hook_pre_sdk(void) {
    record_event(EV_PRE_SDK);
}

static void hook_sdk_init(void) {
    record_event(EV_SDK_INIT);
}

static void mock_ctor_0(void) {
    record_event(EV_CTOR_0);
}

static void mock_ctor_1(void) {
    record_event(EV_CTOR_1);
}

static void mock_ctor_2(void) {
    record_event(EV_CTOR_2);
}

static void hook_b1_check(const DsBootCpuState *cpu) {
    record_event(EV_B1);
    CHECK(cpu->cpsr == DS_BOOT_CPSR_SYSTEM);
    CHECK(cpu->sp_sys == DS_BOOT_SP_SYS_AT_MAIN);
    CHECK(cpu->lr == DS_BOOT_MAIN_RETURN_LR);
    CHECK(DS_MMIO_R32(DS_REG_IME) == 0u);
}

static void hook_mock_main(void) {
    record_event(EV_MAIN);
}

static void test_full_crt0_boot_contract(void) {
    ds_arena_reset();
    g_event_count = 0;

    /* Pre-dirty DTCM, Palette, OAM, and system-page words to prove CRT0 clears/sets them. */
    memset(g_ds_mem.dtcm, 0xEE, DS_DTCM_SIZE);
    memset(g_ds_mem.palette, 0xDD, 0x400u);
    *DS_PTR(u32, DS_PAL_BASE + 0x400u) = 0x55667788u;
    memset(g_ds_mem.oam, 0xCC, 0x400u);
    *DS_PTR(u32, DS_OAM_BASE + 0x400u) = 0x99AABBCCu;
    *DS_PTR(u32, 0x027FFF98u)          = 0x11223344u;
    *DS_PTR(u32, DS_BOOT_SYS_CLEAR_ADDR) = 0xFFFFFFFFu;
    *DS_PTR(u32, 0x027FFFA0u)          = 0x55667788u;
    *DS_PTR(u32, 0x0211EFA0u)          = 0xCAFE1234u;
    DS_MMIO_W16(DS_REG_IME, 1u);

    /* Populate verified BuildInfo (0x02000B84) fields from extracted arm9.bin. */
    ds_ptr bi = DS_ADDR(BuildInfo);
    DS_FIELD_W(ds_ptr, bi, 0x00u, 0x02107220u); /* autoload table start */
    DS_FIELD_W(ds_ptr, bi, 0x04u, 0x02107238u); /* autoload table end */
    DS_FIELD_W(ds_ptr, bi, 0x08u, 0x021019C0u); /* autoload source cursor */
    DS_FIELD_W(ds_ptr, bi, 0x0Cu, 0x021019C0u); /* bss_start */
    DS_FIELD_W(ds_ptr, bi, 0x10u, 0x0211EFA0u); /* bss_end */
    DS_FIELD_W(ds_ptr, bi, 0x14u, 0x00000000u); /* BuildInfo+0x14 = 0 (pre-decompressed) */

    /*
     * Synthetic test fixture for the inferred 24-byte autoload table at 0x02107220
     * and its source payloads at 0x021019C0..0x02107220 (derived from extracted
     * itcm.yaml/dtcm.yaml sizes; NOT a direct dump of retail ROM bytes).
     */
    for (u32 i = 0u; i < 0x55C0u / 4u; i++) {
        *DS_PTR(u32, 0x021019C0u + i * 4u) = 0xA1000000u + i;
    }
    for (u32 i = 0u; i < 0x02A0u / 4u; i++) {
        *DS_PTR(u32, 0x021019C0u + 0x55C0u + i * 4u) = 0xB2000000u + i;
    }
    /* Entry 0: ITCM dest=0x01FF8000, code=0x55C0, bss=0 */
    *DS_PTR(u32, 0x02107220u) = 0x01FF8000u;
    *DS_PTR(u32, 0x02107224u) = 0x000055C0u;
    *DS_PTR(u32, 0x02107228u) = 0x00000000u;
    /* Entry 1: DTCM dest=0x027E0000, code=0x02A0, bss=0x0C00 */
    *DS_PTR(u32, 0x0210722Cu) = 0x027E0000u;
    *DS_PTR(u32, 0x02107230u) = 0x000002A0u;
    *DS_PTR(u32, 0x02107234u) = 0x00000C00u;
    /* Pre-dirty tail of Main BSS to confirm full clear. */
    *DS_PTR(u32, 0x0211EF9Cu) = 0xBAADF00Du;

    /* Populate ARM9_CTOR_START (0x020FCBA0) with 3 mock static constructors + NULL. */
    ds_register_fn(0x020E4C60u, (void *)mock_ctor_0);
    ds_register_fn(0x020E4D04u, (void *)mock_ctor_1);
    ds_register_fn(0x020E4D34u, (void *)mock_ctor_2);
    *DS_PTR(ds_ptr, DS_ADDR(ARM9_CTOR_START) + 0u)  = 0x020E4C60u;
    *DS_PTR(ds_ptr, DS_ADDR(ARM9_CTOR_START) + 4u)  = 0x020E4D04u;
    *DS_PTR(ds_ptr, DS_ADDR(ARM9_CTOR_START) + 8u)  = 0x020E4D34u;
    *DS_PTR(ds_ptr, DS_ADDR(ARM9_CTOR_START) + 12u) = 0u;

    DsBootHooks hooks;
    memset(&hooks, 0, sizeof(hooks));
    hooks.on_autoload_callback = hook_autoload_cb;
    hooks.on_b0_checkpoint     = hook_b0_check;
    hooks.on_pre_sdk_hook      = hook_pre_sdk;
    hooks.on_sdk_init          = hook_sdk_init;
    hooks.on_b1_checkpoint     = hook_b1_check;
    hooks.on_main              = hook_mock_main;
    hooks.abort_on_main_return = 0;

    DsBootStatus status = ds_boot_run(&hooks);
    CHECK(status == DS_BOOT_MAIN_RETURNED);

    const int expected_events[] = {
        EV_AUTOLOAD_CB,
        EV_B0,
        EV_PRE_SDK,
        EV_SDK_INIT,
        EV_CTOR_0,
        EV_CTOR_1,
        EV_CTOR_2,
        EV_B1,
        EV_MAIN
    };
    CHECK(g_event_count == (int)(sizeof(expected_events) / sizeof(expected_events[0])));
    for (int i = 0; i < g_event_count; i++) {
        CHECK(g_events[i] == expected_events[i]);
    }
}

/* --------------------------------------------------------------------------
 * Test 4: Compressed BuildInfo+0x14 path decompressing autoload source+table
 * -------------------------------------------------------------------------- */
static void test_compressed_buildinfo_boot(void) {
    ds_arena_reset();

    /*
     * Small synthetic compressed region starting at 0x021019C0 expanding to 36 bytes:
     *   [0x021019C0..0x021019D8): 24 bytes of ITCM payload (0x33 repeated 24 times)
     *   [0x021019D8..0x021019E4): 12-byte 1-entry autoload table {0x01FF8000, 24, 8}
     * Backward execution order: 12 literal table bytes + 3x 0x33 + backref len=15 +
     * backref len=6 (stream = 22 B, footer = 8 B -> comp = 30 B, extra = 6 B).
     */
    const u8 raw_table24[12] = {
        0x00, 0x80, 0xFF, 0x01, /* dest = 0x01FF8000 */
        0x18, 0x00, 0x00, 0x00, /* code_size = 24 */
        0x08, 0x00, 0x00, 0x00  /* bss_size = 8 */
    };
    u8 exec_stream[22];
    u32 p = 0u;
    exec_stream[p++] = 0x00u; /* Flag1: 8 literals raw_table24[11..4] */
    for (int i = 11; i >= 4; i--) {
        exec_stream[p++] = raw_table24[i];
    }
    exec_stream[p++] = 0x01u; /* Flag2: 4 literals raw_table24[3..0], 3x 0x33, backref len=15 */
    for (int i = 3; i >= 0; i--) {
        exec_stream[p++] = raw_table24[i];
    }
    exec_stream[p++] = 0x33u;
    exec_stream[p++] = 0x33u;
    exec_stream[p++] = 0x33u;
    exec_stream[p++] = 0xC0u; /* len = 12 + 3 = 15 */
    exec_stream[p++] = 0x00u; /* disp = 0 (dist = 3) */
    exec_stream[p++] = 0x80u; /* Flag3: bit7=1 backref len=6, then stop */
    exec_stream[p++] = 0x30u; /* len = 3 + 3 = 6 */
    exec_stream[p++] = 0x00u; /* disp = 0 (dist = 3) */
    CHECK(p == 22u);

    ds_ptr stop_va   = 0x021019C0u;
    ds_ptr comp_end  = stop_va + p + 8u; /* 30 bytes */
    u32    extra     = 36u - (p + 8u);   /* 6 bytes */
    for (u32 i = 0u; i < p; i++) {
        *DS_PTR(u8, stop_va + (p - 1u - i)) = exec_stream[i];
    }
    *DS_PTR(u32, comp_end - 8u) = (8u << 24) | (p + 8u);
    *DS_PTR(u32, comp_end - 4u) = extra;

    /* Pre-dirty ITCM bss target to confirm autoload zeroes it. */
    memset(g_ds_mem.itcm, 0xFF, 0x40u);

    ds_ptr bi = DS_ADDR(BuildInfo);
    DS_FIELD_W(ds_ptr, bi, 0x00u, 0x021019C0u + 24u); /* table start after 24-byte ITCM code */
    DS_FIELD_W(ds_ptr, bi, 0x04u, 0x021019C0u + 36u); /* table end */
    DS_FIELD_W(ds_ptr, bi, 0x08u, 0x021019C0u);       /* autoload src */
    DS_FIELD_W(ds_ptr, bi, 0x0Cu, 0x021019C0u);       /* bss_start */
    DS_FIELD_W(ds_ptr, bi, 0x10u, 0x02101A00u);       /* bss_end */
    DS_FIELD_W(ds_ptr, bi, 0x14u, comp_end);          /* nonzero BuildInfo+0x14! */

    ds_boot_crt0_memory(AutoloadCallback);

    for (u32 i = 0u; i < 24u; i++) {
        CHECK(*DS_PTR(u8, 0x01FF8000u + i) == 0x33u);
    }
    for (u32 i = 24u; i < 32u; i++) {
        CHECK(*DS_PTR(u8, 0x01FF8000u + i) == 0x00u);
    }
    /* Main BSS cleared the decompressed source+table afterwards. */
    for (ds_ptr a = 0x021019C0u; a < 0x02101A00u; a += 4u) {
        CHECK(*DS_PTR(u32, a) == 0u);
    }
}

int main(void) {
    ds_arena_init();
    test_ime_32bit_and_irq_gate();
    test_blz_uncompress_backward();
    test_full_crt0_boot_contract();
    test_compressed_buildinfo_boot();
    ds_arena_shutdown();
    printf("ALL BOOT CONTRACT TESTS PASSED (%d assertions)\n", g_asserts);
    return 0;
}
