/*
 * lsw2-native: Milestone M4.1 Verification Suite.
 *
 * Verifies:
 *   1. 8 ds_* MSL/libc helpers (including ds_sprintf with ds_ptr %s and LP64 %ld/%lu).
 *   2. 4 ARM soft-math / division helpers (_dflt, _dmul, _ll_udiv, _s32_div_f).
 *   3. FX/MTX/MI/ExpHeap helpers (FX_Div, FX_DivAsync+func_020c930c, FX_Sqrt,
 *      func_020c93c8, MTX_Identity44_, MIi_CpuClearFast, func_020c293c, func_020c2944).
 *   4. C++ runtime array ctor/dtor & __register_global_object linked list at 0x0211ef9c.
 *   5. Dispatch registration of runtime + 40 static constructors + Thumb-bit lookup.
 *   6. Full Checkpoint B1 execution via ds_boot_run() invoking all 40 real
 *      __sinit_* constructors from ARM9_CTOR_START (0x020FCBA0).
 */
#include "ds_boot.h"
#include "ds_compat.h"
#include "ds_fn_table.h"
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

/* --------------------------------------------------------------------------
 * Test 1: ds_* MSL / libc Helpers
 * -------------------------------------------------------------------------- */
static void test_ds_libc_helpers(void) {
    ds_arena_reset();
    ds_fn_table_register_runtime();

    const ds_ptr buf_a = 0x02200000u;
    const ds_ptr buf_b = 0x02200100u;
    const ds_ptr buf_c = 0x02200200u;

    CHECK(ds_memset(buf_a, 0x5A, 16u) == buf_a);
    for (u32 i = 0u; i < 16u; i++) {
        CHECK(*DS_PTR(u8, buf_a + i) == 0x5Au);
    }

    CHECK(ds_memcpy(buf_b, buf_a, 16u) == buf_b);
    CHECK(ds_memcmp(buf_a, buf_b, 16u) == 0);
    *DS_PTR(u8, buf_b + 7u) = 0x5Bu;
    CHECK(ds_memcmp(buf_a, buf_b, 16u) < 0);
    CHECK(ds_memcmp(buf_b, buf_a, 16u) > 0);
    CHECK(ds_memcmp(buf_a, buf_b, 0u) == 0);

    memcpy(DS_PTR(char, buf_a), "Hello", 6u);
    memcpy(DS_PTR(char, buf_b), ", DS!", 6u);
    CHECK(ds_strcpy(buf_c, buf_a) == buf_c);
    CHECK(strcmp(DS_PTR(const char, buf_c), "Hello") == 0);
    CHECK(ds_strcat(buf_c, buf_b) == buf_c);
    CHECK(strcmp(DS_PTR(const char, buf_c), "Hello, DS!") == 0);

    CHECK(ds_strchr(buf_c, 'D') == buf_c + 7u);
    CHECK(ds_strchr(buf_c, '\0') == buf_c + 10u);
    CHECK(ds_strchr(buf_c, 'Z') == 0u);

    /* ds_sprintf with %s (ds_ptr), %d, %02d, %x, %%, width, precision, %ld/%lu */
    const ds_ptr fmt_va = 0x02200300u;
    const ds_ptr arg_va = 0x02200380u;
    const ds_ptr out_va = 0x02200400u;
    strcpy(DS_PTR(char, arg_va), "Tatooine");
    strcpy(DS_PTR(char, fmt_va), "%s: %d:%02d [0x%04X] 100%% ld=%ld lu=%lu");
    s32 len = ds_sprintf(out_va, fmt_va, arg_va, 7, 5, 0x2Au, (s32)-42, (u32)3000000000u);
    const char *expected = "Tatooine: 7:05 [0x002A] 100% ld=-42 lu=3000000000";
    CHECK(len == (s32)strlen(expected));
    CHECK(strcmp(DS_PTR(const char, out_va), expected) == 0);

    CHECK(ds_lookup_fn(DS_ADDR(abort)) == (void *)ds_abort);
    CHECK(ds_lookup_fn(DS_ADDR(sprintf)) == (void *)ds_sprintf);
}

/* --------------------------------------------------------------------------
 * Test 2: ARM Soft-Math / Division Helpers
 * -------------------------------------------------------------------------- */
static void test_soft_math_helpers(void) {
    CHECK(_s32_div_f(100, 7) == 14);
    CHECK(_s32_div_f(-100, 7) == -14);
    CHECK(_s32_div_f(INT32_MIN, -1) == INT32_MIN);
    CHECK(_s32_div_f(42, 0) == 42);

    CHECK(_ll_udiv(((u64)0x1FF6210u * 5ull) >> 0, 0x1FF6210ull) == 5ull);
    CHECK(_ll_udiv(((u64)0x20000000ull) << 6, 0x1FF6210ull) == ((((u64)0x20000000ull) << 6) / 0x1FF6210ull));
    CHECK(_ll_udiv(123456789ull, 0ull) == 123456789ull);

    f64 d_exp = (f64)(-12345);
    u64 d_bits;
    memcpy(&d_bits, &d_exp, 8);
    CHECK(_dflt(-12345) == (s32)(u32)d_bits);

    f64 p_exp = 0.01 * (f64)777;
    u64 p_bits;
    memcpy(&p_bits, &p_exp, 8);
    CHECK(_dmul(0.01, (f64)777) == (s32)(u32)p_bits);
}

/* --------------------------------------------------------------------------
 * Test 3: FX / MTX / MI / ExpHeap Accessor Helpers
 * -------------------------------------------------------------------------- */
static void test_fx_mtx_mi_helpers(void) {
    ds_arena_reset();

    /* FX_Div: 1.0 / 2.0 == 0.5 (0x800), 1.0 / 3.0 == 0x555 (rounds +0x80000 >> 20) */
    CHECK(FX_Div(0x1000, 0x2000) == 0x800);
    CHECK(FX_Div(0x1000, 0x3000) == 0x555);
    FX_DivAsync(0x2000, 0x3000);
    CHECK(func_020c930c() == 0xAAB);

    /* FX_Sqrt: <=0 -> 0; sqrt(4.0) == 2.0 (0x2000); sqrt(2.0) == 0x16A1 */
    CHECK(FX_Sqrt(0) == 0);
    CHECK(FX_Sqrt(-0x1000) == 0);
    CHECK(FX_Sqrt(0x4000) == 0x2000);
    CHECK(FX_Sqrt(0x2000) == 0x16A1);

    /* func_020c93c8 (32-bit hardware mod) */
    CHECK(func_020c93c8(100, 7) == 2);
    CHECK(func_020c93c8(-100, 7) == -2);

    /* MTX_Identity44_ */
    const ds_ptr mtx_va = 0x02201000u;
    memset(DS_PTR(u8, mtx_va), 0xAA, 64u);
    CHECK(MTX_Identity44_(mtx_va) == (s32)(mtx_va + 0x40u));
    const s32 *m = DS_PTR(const s32, mtx_va);
    for (int i = 0; i < 16; i++) {
        CHECK(m[i] == ((i % 5 == 0) ? 0x1000 : 0));
    }

    /* MIi_CpuClearFast */
    const ds_ptr clr_va = 0x02201100u;
    MIi_CpuClearFast(0xCAFEBABEu, clr_va, 32u);
    for (u32 i = 0u; i < 8u; i++) {
        CHECK(DS_PTR(const u32, clr_va)[i] == 0xCAFEBABEu);
    }

    /* func_020c293c / func_020c2944 (-0xC s32 / -0xE u16->u8) */
    const ds_ptr blk_va = 0x02201200u;
    *DS_PTR(s32, blk_va - 0xCu) = 0x12345678;
    *DS_PTR(u16, blk_va - 0xEu) = 0xAB42u;
    CHECK(func_020c293c(blk_va) == 0x12345678);
    CHECK(func_020c2944(blk_va) == 0x42u);
}

/* --------------------------------------------------------------------------
 * Test 4: C++ Array Ctor/Dtor & Global Destructor Chain
 * -------------------------------------------------------------------------- */
static ds_ptr g_trace_va[16];
static int    g_trace_n = 0;

static void mock_elem_ctor(ds_ptr elem_va) {
    CHECK(g_trace_n < 16);
    g_trace_va[g_trace_n++] = elem_va;
    DS_FIELD_W(u32, elem_va, 0u, 0x11110000u + (u32)g_trace_n);
}

static void mock_elem_dtor(ds_ptr elem_va) {
    CHECK(g_trace_n < 16);
    g_trace_va[g_trace_n++] = elem_va;
}

static void test_cpp_array_and_dtor_runtime(void) {
    ds_arena_reset();
    ds_fn_table_register_runtime();

    const ds_ptr ctor_va = 0x02090000u;
    const ds_ptr dtor_va = 0x02090010u;
    ds_register_fn(ctor_va, (void *)mock_elem_ctor);
    ds_register_fn(dtor_va, (void *)mock_elem_dtor);

    /* func_020e4600 with 8-byte cookie */
    g_trace_n = 0;
    const ds_ptr raw_va  = 0x02202000u;
    ds_ptr       arr_va  = func_020e4600(raw_va, 3u, 16u, 8u, ctor_va, dtor_va);
    CHECK(arr_va == raw_va + 8u);
    CHECK(DS_FIELD_R(u32, arr_va, -4) == 3u);
    CHECK(DS_FIELD_R(u32, arr_va, -8) == 16u);
    CHECK(g_trace_n == 3);
    CHECK(g_trace_va[0] == arr_va + 0u);
    CHECK(g_trace_va[1] == arr_va + 16u);
    CHECK(g_trace_va[2] == arr_va + 32u);

    /* func_020e4600 with 0-byte cookie */
    g_trace_n = 0;
    ds_ptr arr0_va = func_020e4600(0x02202100u, 2u, 8u, 0u, ctor_va, 0u);
    CHECK(arr0_va == 0x02202100u);
    CHECK(g_trace_n == 2);

    /* func_020e47fc / func_020e476c destroy in reverse order */
    g_trace_n = 0;
    func_020e47fc((s32)arr_va, 3, 16, (s32)dtor_va);
    CHECK(g_trace_n == 3);
    CHECK(g_trace_va[0] == arr_va + 32u);
    CHECK(g_trace_va[1] == arr_va + 16u);
    CHECK(g_trace_va[2] == arr_va + 0u);

    /* __register_global_object linked list at 0x0211ef9c */
    DS_GLOBAL(ds_ptr, __global_destructor_chain) = 0u;
    const ds_ptr n1 = 0x02202200u;
    const ds_ptr n2 = 0x02202220u;
    __register_global_object((s32)0x02203000u, (s32)dtor_va, n1);
    __register_global_object((s32)0x02203100u, (s32)dtor_va, n2);
    CHECK(DS_GLOBAL(ds_ptr, __global_destructor_chain) == n2);
    CHECK(DS_FIELD_R(ds_ptr, n2, 0u) == n1);
    CHECK(DS_FIELD_R(ds_ptr, n2, 4u) == dtor_va);
    CHECK(DS_FIELD_R(ds_ptr, n2, 8u) == 0x02203100u);
    CHECK(DS_FIELD_R(ds_ptr, n1, 0u) == 0u);
}

/* --------------------------------------------------------------------------
 * Test 5 & 6: All 40 Static Constructors & Checkpoint B1 via ds_boot_run()
 * -------------------------------------------------------------------------- */
static int            g_b0_called = 0;
static int            g_b1_called = 0;
static DsBootCpuState g_b0_cpu;
static DsBootCpuState g_b1_cpu;

static void on_b0(const DsBootCpuState *cpu) {
    g_b0_called += 1;
    g_b0_cpu = *cpu;
}

static void on_b1(const DsBootCpuState *cpu) {
    g_b1_called += 1;
    g_b1_cpu = *cpu;
}

static void test_40_ctors_and_checkpoint_b1(void) {
    static const ds_ptr k_ctor_addrs[40] = {
        DS_ADDR(__sinit_020e4c60), DS_ADDR(__sinit_020e4d04), DS_ADDR(__sinit_020e4d34), DS_ADDR(__sinit_020e4d58),
        DS_ADDR(__sinit_020e4d88), DS_ADDR(__sinit_020e4e34), DS_ADDR(__sinit_020e4e64), DS_ADDR(__sinit_020e4ea0),
        DS_ADDR(__sinit_020e4ec8), DS_ADDR(__sinit_020e4edc), DS_ADDR(__sinit_020e4efc), DS_ADDR(__sinit_020e4f10),
        DS_ADDR(__sinit_020e4f3c), DS_ADDR(__sinit_020e4f68), DS_ADDR(__sinit_020e4fb0), DS_ADDR(__sinit_020e4fc4),
        DS_ADDR(__sinit_020e5014), DS_ADDR(__sinit_020e5040), DS_ADDR(__sinit_020e506c), DS_ADDR(__sinit_020e5098),
        DS_ADDR(__sinit_020e50c4), DS_ADDR(__sinit_020e50f0), DS_ADDR(__sinit_020e5104), DS_ADDR(__sinit_020e5168),
        DS_ADDR(__sinit_020e535c), DS_ADDR(__sinit_020e5388), DS_ADDR(__sinit_020e5528), DS_ADDR(__sinit_020e5554),
        DS_ADDR(__sinit_020e55c8), DS_ADDR(__sinit_020e55f4), DS_ADDR(__sinit_020e5634), DS_ADDR(__sinit_020e57ac),
        DS_ADDR(__sinit_020e57fc), DS_ADDR(__sinit_020e5888), DS_ADDR(__sinit_020e58e4), DS_ADDR(__sinit_020e5934),
        DS_ADDR(__sinit_020e5948), DS_ADDR(__sinit_020e595c), DS_ADDR(__sinit_020e5988), DS_ADDR(__sinit_020e5b4c),
    };

    ds_arena_reset();
    g_b0_called           = 0;
    g_b1_called           = 0;

    ds_fn_table_register_runtime();
    ds_fn_table_register_ctors();

    /* Verify all 40 constructors (and Thumb-bit lookups) resolve cleanly. */
    for (u32 i = 0u; i < 40u; i++) {
        void *fn = ds_lookup_fn(k_ctor_addrs[i]);
        CHECK(fn != NULL);
        CHECK(ds_lookup_fn(k_ctor_addrs[i] | 1u) == fn);
    }

    /* Populate ARM9_CTOR_START (0x020FCBA0) with all 40 addresses + NULL terminator. */
    ds_ptr ctor_tab = DS_ADDR(ARM9_CTOR_START);
    for (u32 i = 0u; i < 40u; i++) {
        *DS_PTR(ds_ptr, ctor_tab + i * 4u) = k_ctor_addrs[i];
    }
    *DS_PTR(ds_ptr, ctor_tab + 40u * 4u) = 0u;

    /* Empty BuildInfo (0x02000b84): no compressed payload, empty autoload/BSS table. */
    ds_ptr build_info = DS_ADDR(BuildInfo);
    memset(DS_PTR(u8, build_info), 0, 0x20u);

    DsBootHooks hooks;
    memset(&hooks, 0, sizeof(hooks));
    hooks.on_b0_checkpoint = on_b0;
    hooks.on_sdk_init      = func_020c96f8;
    hooks.on_b1_checkpoint = on_b1;
    /* on_static_initializers == NULL -> executes real ds_boot_call_static_initializers() */

    CHECK(ds_boot_run(&hooks) == DS_BOOT_OK);
    CHECK(g_b0_called == 1);
    CHECK(g_b1_called == 1);
    CHECK(g_b1_cpu.sp_sys == DS_BOOT_SP_SYS_AT_MAIN);
    CHECK(g_b1_cpu.lr == DS_BOOT_MAIN_RETURN_LR);

    /* Spot-check __sinit_020e4c60 (DTCM object + 2x2 arrays). */
    CHECK(DS_FIELD_R(ds_ptr, 0x027e0308u, 0u) == DS_ADDR(data_020fe5dc));
    CHECK(DS_FIELD_R(u8, 0x027e0308u, 0x35u) == 0xAu);
    CHECK(DS_FIELD_R(ds_ptr, DS_ADDR(data_021019f4), 0u) == DS_ADDR(data_020fe5dc));
    CHECK(DS_FIELD_R(ds_ptr, DS_ADDR(data_02101a64) + 0x38u, 0u) == DS_ADDR(data_020fe5dc));

    /* Spot-check __sinit_020e4d34 (data_020fdbb0). */
    CHECK(DS_FIELD_R(u16, DS_ADDR(data_020fdbb0), 0u) == 0x1555u);
    CHECK(DS_FIELD_R(s32, DS_ADDR(data_020fdbb0), 4u) == 0x40000);
    CHECK(DS_FIELD_R(s32, DS_ADDR(data_020fdbb0), 8u) == 0x40000);

    /* Spot-check __sinit_020e4d88 (distance rows at data_020fdc48 + 0x18). */
    ds_ptr dist_rows = DS_ADDR(data_020fdc48) + 0x18u;
    CHECK(DS_FIELD_R(s32, dist_rows, 0u) == (30 << 12));
    CHECK(DS_FIELD_R(s32, dist_rows, 4u) == (60 << 12));
    CHECK(DS_FIELD_R(s32, dist_rows, 8u) == (100 << 12));
    CHECK(DS_FIELD_R(s32, dist_rows + 4u * 20u, 0u) == (10 << 12));
    CHECK(DS_FIELD_R(s32, dist_rows + 4u * 20u, 4u) == (100 << 12));
    CHECK(DS_FIELD_R(s32, dist_rows + 4u * 20u, 8u) == (150 << 12));

    /* Spot-check __sinit_020e4e34 + __sinit_020e5168 + __sinit_020e57ac (func_02007f24). */
    CHECK(DS_GLOBAL(s32, data_020fdd60) == (s32)(4096.0 * 0.6));
    CHECK(DS_GLOBAL(s32, data_02101b70) == 0x1000);
    CHECK(DS_FIELD_R(s32, DS_ADDR(data_020ff05c), 0u) == (s32)(4096.0 * 0.05));
    CHECK(DS_FIELD_R(s32, DS_ADDR(data_020ff05c), 12u * 12u) == (s32)(4096.0 * 3.0));
    CHECK(DS_GLOBAL(s32, data_020ff9ac) == (s32)(4096.0 * (f64)3.1415927f));
    CHECK(DS_FIELD_R(s32, DS_ADDR(data_020ff9a0), 0u) == 0x1000);
    CHECK(DS_GLOBAL(s32, data_020ff9a4) == 0x800);

    /* Spot-check __sinit_020e57fc (FX_Div + FX_Sqrt). */
    s32 expected_lim = FX_Sqrt(FX_Div(0x7FFFFFFF, 0x3000)) - 0x20000;
    CHECK(DS_FIELD_R(s32, DS_ADDR(data_020ff9b0), 0u) == expected_lim);
    CHECK((DS_FIELD_R(u32, DS_ADDR(data_02109c74), 0u) & 1u) == 1u);
    CHECK((DS_FIELD_R(u32, DS_ADDR(data_02109c74), 4u) & 1u) == 1u);

    /* Spot-check __sinit_020e5988 (pool1 & pool2 free lists). */
    ds_ptr pool1_988 = DS_ADDR(data_0210f0f4);
    CHECK(DS_FIELD_R(s32, pool1_988, 0x30u) == 0x1000);
    CHECK(DS_FIELD_R(ds_ptr, pool1_988, 144u) == pool1_988 + 152u);
    CHECK(DS_FIELD_R(ds_ptr, pool1_988 + 62u * 152u, 144u) == pool1_988 + 63u * 152u);
    CHECK(DS_FIELD_R(ds_ptr, pool1_988 + 0x2000u, 1528u) == 0u);
    CHECK(DS_FIELD_R(ds_ptr, pool1_988 + 0x2000u, 1700u) == pool1_988);
    ds_ptr mgr_988 = DS_ADDR(data_0210e1ec);
    CHECK(DS_FIELD_R(ds_ptr, mgr_988, 1280u) == DS_ADDR(data_0210e6d8));
    CHECK(DS_FIELD_R(ds_ptr, mgr_988, 1284u) == DS_ADDR(data_0210e4f8));

    /* Spot-check __sinit_020e5b4c (116-byte & 20-byte free lists). */
    ds_ptr pool1_b4c = DS_ADDR(data_0211179c);
    CHECK(DS_FIELD_R(ds_ptr, pool1_b4c, 0u) == DS_ADDR(data_021012c4));
    CHECK(DS_FIELD_R(ds_ptr, pool1_b4c, 108u) == pool1_b4c + 116u);
    CHECK(DS_FIELD_R(u32, pool1_b4c, 1848u) == 0u);
    CHECK(DS_FIELD_R(ds_ptr, pool1_b4c, 1984u) == pool1_b4c);
    CHECK(DS_FIELD_R(ds_ptr, pool1_b4c, 2000u) == DS_ADDR(data_02111f60) + 20u);
    CHECK(DS_FIELD_R(u32, pool1_b4c, 3260u) == 0u);
    CHECK(DS_FIELD_R(ds_ptr, pool1_b4c, 3300u) == DS_ADDR(data_02111f60));

    /* Walk __global_destructor_chain and verify exact count == 21 registered nodes. */
    u32    dtor_count = 0u;
    ds_ptr cur        = DS_GLOBAL(ds_ptr, __global_destructor_chain);
    while (cur != 0u) {
        CHECK(DS_FIELD_R(ds_ptr, cur, 4u) != 0u);
        cur = DS_FIELD_R(ds_ptr, cur, 0u);
        dtor_count += 1u;
        CHECK(dtor_count <= 32u);
    }
    CHECK(dtor_count == 21u);
}

int main(void) {
    ds_arena_init();
    test_ds_libc_helpers();
    test_soft_math_helpers();
    test_fx_mtx_mi_helpers();
    test_cpp_array_and_dtor_runtime();
    test_40_ctors_and_checkpoint_b1();
    ds_arena_shutdown();
    printf("[m4_1_tests] PASS (%d assertions)\n", g_asserts);
    return 0;
}
