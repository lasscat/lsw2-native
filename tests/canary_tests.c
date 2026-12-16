/*
 * lsw2-native: Milestone M1 Core Runtime & 20-Function Canary Test Suite.
 *
 * Verifies:
 *   1. 32-bit NDS Virtual Arena address translation, mirrors, and scratch stack.
 *   2. Bit-exact NDS hardware DIV & SQRT (both direct helpers and MMIO regs).
 *   3. Virtual dispatch (`DS_VCALL`) via 32-bit NDS vtable pointers in DS RAM.
 *   4. Execution of converted canary game functions across all 5 categories:
 *      plain C, M2C_FIELD, MMIO (DIV/SQRT/GX/VCOUNT/POWCNT1), .cpp vcalls,
 *      u32 pointer casts, and job-tier AABB math.
 */
#include "ds_compat.h"
#include "game_protos.h"

#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static int g_tests_run = 0;

#define CHECK(cond)                                                                      \
    do {                                                                                 \
        g_tests_run++;                                                                   \
        if (!(cond)) {                                                                   \
            fprintf(stderr, "FAIL %s:%d: %s\n", __FILE__, __LINE__, #cond);              \
            exit(1);                                                                     \
        }                                                                                \
    } while (0)

/* --------------------------------------------------------------------------
 * Mock callees for cross-function canary tests (linked only in test binary)
 * -------------------------------------------------------------------------- */
static int    g_mock_calls   = 0;
static ds_ptr g_mock_arg0    = 0;
static ds_ptr g_mock_arg1    = 0;
static s32    g_mock_arg2    = 0;
static s32    g_mock_slot08  = 0;
static s32    g_mock_slot0c  = 0;
static s32    g_mock_slot30  = 0;
static u16    g_mock_slot30w = 0;

static void mock_vcall_slot08(ds_ptr mgr, ds_ptr self) {
    g_mock_slot08++;
    g_mock_arg0 = mgr;
    g_mock_arg1 = self;
}

static void mock_vcall_slot0c(ds_ptr mgr, ds_ptr self) {
    g_mock_slot0c++;
    g_mock_arg0 = mgr;
    g_mock_arg1 = self;
}

static void mock_vcall_slot30(ds_ptr obj, u16 w, s32 flag) {
    g_mock_slot30++;
    g_mock_arg0    = obj;
    g_mock_slot30w = w;
    g_mock_arg2    = flag;
}

void func_01ff90f8(ds_ptr self, ds_ptr n1, ds_ptr n2) {
    g_mock_calls++;
    g_mock_arg0 = self;
    g_mock_arg1 = n1;
    CHECK(n1 == n2);
    /* Simulate emptying the owner's list at +4 */
    DS_FIELD_W(ds_ptr, self, 4, 0u);
}

void func_0202c698(ds_ptr self, ds_ptr child, s32 flag) {
    g_mock_calls += 10;
    g_mock_arg0 = self;
    g_mock_arg1 = child;
    g_mock_arg2 = flag;
}

void func_0205e84c(s32 p) {
    g_mock_calls++;
    g_mock_arg0 = (ds_ptr)p;
}

s32 FX_Div(s32 num, s32 den) {
    return (s32)ds_hw_div64(((s64)num) << 12, (s64)den);
}

static ds_ptr g_mock_dad8_ret = 0;
ds_ptr func_0208dad8(u32 id) {
    DS_UNUSED(id);
    return g_mock_dad8_ret;
}

void game_actor_clear_slot_flag(s32 obj, s32 arg1) {
    g_mock_calls += 100;
    g_mock_arg0 = (ds_ptr)obj;
    g_mock_arg2 = arg1;
}

void func_02003b5c(ds_ptr obj) {
    g_mock_calls += 1000;
    g_mock_arg0 = obj;
}

void NNS_G3dGeFlushBuffer(void) {
    g_mock_calls += 1;
}

s32 G3X_GetClipMtx(ds_ptr mtx_out) {
    /* Write a recognizable pattern into the DS scratch buffer */
    DS_FIELD_W(u32, mtx_out, 0, 0xCAFEBABEu);
    DS_FIELD_W(u32, mtx_out, 4, 0x12345678u);
    return 0; /* ready */
}

void MTX_Copy44To43_(ds_ptr src, ds_ptr dst) {
    g_mock_calls += 10;
    DS_FIELD_W(u32, dst, 0, DS_FIELD_R(u32, src, 0));
    DS_FIELD_W(u32, dst, 4, DS_FIELD_R(u32, src, 4));
}

s32 func_020cf528(ds_ptr m) {
    g_mock_calls += 100;
    g_mock_arg0 = m;
    return 0;
}

/* --------------------------------------------------------------------------
 * Test Cases
 * -------------------------------------------------------------------------- */

static void test_arena_and_stack(void) {
    ds_arena_reset();

    /* Main RAM + 4 MiB mirror */
    DS_FIELD_W(u32, 0x02100000u, 0x10, 0xDEADBEEFu);
    CHECK(DS_FIELD_R(u32, 0x02100010u, 0) == 0xDEADBEEFu);
    CHECK(DS_FIELD_R(u32, 0x02500010u, 0) == 0xDEADBEEFu);
    CHECK(ds_host_to_va(ds_va_to_host(0x02100010u)) == 0x02100010u);

    /* ITCM + low-memory mirror */
    DS_FIELD_W(u32, 0x01FF8040u, 0, 0x11223344u);
    CHECK(DS_FIELD_R(u32, 0x00000040u, 0) == 0x11223344u);
    CHECK(ds_host_to_va(ds_va_to_host(0x01FF8040u)) == 0x01FF8040u);

    /* DTCM, Sys RAM, Palette, VRAM, OAM round-trips */
    CHECK(ds_host_to_va(ds_va_to_host(0x027E038Cu)) == 0x027E038Cu);
    CHECK(ds_host_to_va(ds_va_to_host(0x027FFC3Cu)) == 0x027FFC3Cu);
    CHECK(ds_host_to_va(ds_va_to_host(0x05000100u)) == 0x05000100u);
    CHECK(ds_host_to_va(ds_va_to_host(0x06010000u)) == 0x06010000u);
    CHECK(ds_host_to_va(ds_va_to_host(0x07000080u)) == 0x07000080u);

    /* Scratch stack nesting and alignment */
    ds_ptr m0 = ds_stack_mark();
    ds_ptr a  = ds_stack_alloc(13u);
    ds_ptr b  = ds_stack_alloc(64u);
    CHECK(a == DS_SCRATCH_BASE);
    CHECK((b & 7u) == 0u && b == a + 16u);
    DS_FIELD_W(u32, b, 60, 0x55AA55AAu);
    CHECK(DS_FIELD_R(u32, b, 60) == 0x55AA55AAu);
    ds_stack_restore(m0);
    CHECK(ds_stack_mark() == m0);
}

static void test_hw_div_sqrt(void) {
    ds_arena_reset();

    /* Direct helper semantics */
    CHECK(ds_hw_div32(100, 7) == 14);
    CHECK(ds_hw_rem32(100, 7) == 2);
    CHECK(ds_hw_div32(5, 0) == -1);
    CHECK(ds_hw_div32(-5, 0) == 1);
    CHECK(ds_hw_rem32(-5, 0) == -5);
    CHECK(ds_hw_div64(INT64_MIN, -1) == INT64_MIN);
    CHECK(ds_hw_rem64(INT64_MIN, -1) == 0);
    CHECK(ds_hw_sqrt32(0u) == 0u);
    CHECK(ds_hw_sqrt32(0x10000u) == 256u);
    CHECK(ds_hw_sqrt64(0xFFFFFFFFFFFFFFFFull) == 0xFFFFFFFFu);

    /* MMIO register divider mode 0 (32/32) + divide-by-zero flag */
    DS_MMIO_W16(DS_REG_DIVCNT, 0u);
    DS_MMIO_W32(DS_REG_DIV_NUMER, (u32)-42);
    DS_MMIO_W32(DS_REG_DIV_DENOM, 0u);
    CHECK((DS_MMIO_R16(DS_REG_DIVCNT) & 0x8000u) == 0u);
    CHECK((DS_MMIO_R16(DS_REG_DIVCNT) & 0x4000u) != 0u);
    CHECK((s32)DS_MMIO_R32(DS_REG_DIV_RESULT) == 1);
    CHECK((s32)DS_MMIO_R32(DS_REG_DIVREM_RESULT) == -42);

    /* MMIO register sqrt mode 1 (64-bit) */
    DS_MMIO_W16(DS_REG_SQRTCNT, 1u);
    DS_MMIO_W64(DS_REG_SQRT_PARAM, 1000000000000ull);
    CHECK((DS_MMIO_R16(DS_REG_SQRTCNT) & 0x8000u) == 0u);
    CHECK(DS_MMIO_R32(DS_REG_SQRT_RESULT) == 1000000u);
}

static void test_canary_plain_and_job(void) {
    ds_arena_reset();

    /* 1. func_01ff84a8 (M2C_FIELD bit test) */
    ds_ptr obj = 0x02120000u;
    DS_FIELD_W(s32, obj, 0x84, 0);
    CHECK(func_01ff84a8(obj) == 1);
    DS_FIELD_W(s32, obj, 0x84, 1);
    CHECK(func_01ff84a8(obj) == 2);
    DS_FIELD_W(s32, obj, 0x84, 2);
    CHECK(func_01ff84a8(obj) == 0);

    /* 2. func_01ff9c88 (job-tier 3D AABB containment test) */
    ds_ptr box = 0x02120100u;
    ds_ptr pt  = 0x02120200u;
    /* center = (10, 20, 30), extent = (5, 5, 5) */
    DS_FIELD_W(s32, box, 0x04, 10);
    DS_FIELD_W(s32, box, 0x08, 20);
    DS_FIELD_W(s32, box, 0x0c, 30);
    DS_FIELD_W(s32, box, 0x28, 5);
    DS_FIELD_W(s32, box, 0x2c, 5);
    DS_FIELD_W(s32, box, 0x30, 5);
    DS_FIELD_W(s32, pt, 0x00, 15);
    DS_FIELD_W(s32, pt, 0x04, 15);
    DS_FIELD_W(s32, pt, 0x08, 35);
    CHECK(func_01ff9c88(box, pt) == 1);
    DS_FIELD_W(s32, pt, 0x08, 36);
    CHECK(func_01ff9c88(box, pt) == 0);

    /* 3. func_01ff9e38 (Q12 fixed-point Box/Sphere overlap) */
    ds_ptr sph = 0x02120300u;
    /* box center = (0,0,0), half = (1.0, 1.0, 1.0) in Q12 (0x1000) */
    DS_FIELD_W(s32, box, 0x04, 0);
    DS_FIELD_W(s32, box, 0x08, 0);
    DS_FIELD_W(s32, box, 0x0c, 0);
    DS_FIELD_W(s32, box, 0x28, 0x1000);
    DS_FIELD_W(s32, box, 0x2c, 0x1000);
    DS_FIELD_W(s32, box, 0x30, 0x1000);
    /* sphere at (1.5, 0, 0), radius = 0.5 -> grazing overlap */
    DS_FIELD_W(s32, sph, 0x04, 0x1800);
    DS_FIELD_W(s32, sph, 0x08, 0);
    DS_FIELD_W(s32, sph, 0x0c, 0);
    DS_FIELD_W(s32, sph, 0x30, 0x0800);
    CHECK(func_01ff9e38(box, sph) == 1);
    /* move sphere to (2.0, 0, 0), radius = 0.5 -> separated */
    DS_FIELD_W(s32, sph, 0x04, 0x2000);
    CHECK(func_01ff9e38(box, sph) == 0);

    /* 4. func_01ff90a8 (Owner struct with ds_ptr fields at +4 and +0x18) */
    g_mock_calls = 0;
    ds_ptr owner = 0x02120400u;
    DS_FIELD_W(ds_ptr, owner, 0x04, 0x02120504u); /* link4 = node + 4 */
    DS_FIELD_W(ds_ptr, owner, 0x18, 0x02120600u); /* child18 */
    func_01ff90a8(owner);
    CHECK(g_mock_calls == 11);
    CHECK(g_mock_arg1 == 0x02120600u);
    CHECK(g_mock_arg2 == 1);

    /* 5. func_02008248 (u32/s32 pointer return & slot freeing) */
    g_mock_calls = 0;
    ds_ptr p = 0x02120700u;
    DS_FIELD_W(ds_ptr, p, 16, 0x02130000u);
    DS_FIELD_W(ds_ptr, p, 20, 0x02130040u);
    s32 ret = func_02008248(p);
    CHECK((ds_ptr)ret == p);
    CHECK(g_mock_calls == 2);
    CHECK(DS_FIELD_R(s32, p, 16) == 0 && DS_FIELD_R(s32, p, 20) == 0);
}

static void test_canary_mmio(void) {
    ds_arena_reset();

    /* 1. func_01ffa494 (H-blank IRQ: VCOUNT MMIO + DTCM globals & IRQ check flag) */
    ds_ptr table_va = 0x02140000u;
    ds_ptr dst_va   = 0x02141000u;
    DS_GLOBAL(ds_ptr, data_027e0390) = table_va;
    DS_GLOBAL(ds_ptr, data_027e038c) = dst_va;
    /* Scanline 10 -> copies line 11 (offset 11 * 16 = 176 bytes) */
    DS_FIELD_W(s32, table_va, 11 * 16 + 0, 101);
    DS_FIELD_W(s32, table_va, 11 * 16 + 4, 202);
    DS_FIELD_W(s32, table_va, 11 * 16 + 8, 303);
    DS_FIELD_W(s32, table_va, 11 * 16 + 12, 404);
    DS_MMIO_W16(DS_REG_VCOUNT, 10u);
    func_01ffa494();
    CHECK(DS_FIELD_R(s32, dst_va, 0) == 101);
    CHECK(DS_FIELD_R(s32, dst_va, 4) == 202);
    CHECK(DS_FIELD_R(s32, dst_va, 8) == 303);
    CHECK(DS_FIELD_R(s32, dst_va, 12) == 404);
    CHECK((DS_FIELD_R(u32, DS_ADDR(SDK_AUTOLOAD_DTCM_START), 0x3FC0 + 0x38) & 2u) == 2u);

    /* 2. func_0200171c (POWCNT1 RMW + DTCM global + Main RAM M2C_FIELD) */
    DS_MMIO_W16(DS_REG_POWCNT1, 0x000Fu);
    DS_GLOBAL(s32, data_027e02a8) = 0x201;
    func_0200171c(0);
    CHECK(DS_GLOBAL(s32, data_027e02a8) == 0x001);
    CHECK(DS_MMIO_R16(DS_REG_POWCNT1) == 0x800Fu);
    CHECK(DS_FIELD_R(u8, DS_ADDR(data_02103374), 0x722) == 0x80u);
    CHECK(DS_FIELD_R(u8, DS_ADDR(data_02103374), 0xE46) == 0x80u);

    /* 3. func_02007eb4 (64-bit hardware SQRT distance: (3,0,4) -> 5 in Q12) */
    ds_ptr out_va = 0x02150000u;
    ds_ptr a1_va  = 0x02150010u;
    ds_ptr a2_va  = 0x02150020u;
    DS_FIELD_W(s32, a1_va, 0, 3 * 4096);
    DS_FIELD_W(s32, a1_va, 8, 4 * 4096);
    DS_FIELD_W(s32, a2_va, 0, 0);
    DS_FIELD_W(s32, a2_va, 8, 0);
    func_02007eb4(out_va, a1_va, a2_va);
    CHECK(DS_FIELD_R(u32, out_va, 0) == 5u * 4096u);

    /* 4. func_02008f50 (64/64 hardware DIV + 64-bit SQRT normalize + plane hit) */
    ds_ptr hit_va = 0x02150100u;
    ds_ptr b_va   = 0x02150120u;
    DS_FIELD_W(s32, b_va, 0, 0x1000);  /* b.x = 1.0 */
    DS_FIELD_W(s32, b_va, 4, 0x0000);  /* b.y = 0.0 */
    DS_FIELD_W(s32, b_va, 8, 0x2000);  /* b.z = 2.0 */
    ds_vec3 dir = { 0x3000, 0x4000, 0 }; /* (3, 4, 0) -> unit (0.6, 0.8, 0) */
    func_02008f50(hit_va, 0x4000, b_va, dir); /* plane y = 4.0 -> t = 4 / 0.8 = 5 -> x = 1 + 5*0.6 = 4.0 */
    s32 hx = DS_FIELD_R(s32, hit_va, 0);
    s32 hy = DS_FIELD_R(s32, hit_va, 4);
    s32 hz = DS_FIELD_R(s32, hit_va, 8);
    CHECK(hx >= 0x3FF0 && hx <= 0x4010);
    CHECK(hy == 0x4000);
    CHECK(hz == 0x2000);

    /* 5. func_0200c38c (GX matrix MMIO + ds_stack_alloc(64)) */
    g_mock_calls  = 0;
    ds_ptr gx_obj = 0x02160000u;
    DS_FIELD_W(u8, gx_obj, 0x3CD, 1);
    DS_FIELD_W(u8, gx_obj, 0x3CE, 7);
    func_0200c38c(gx_obj);
    CHECK(DS_FIELD_R(s8, gx_obj, 0x3CC) == 1);
    CHECK(DS_FIELD_R(u32, gx_obj, 0x39C) == 0xCAFEBABEu);
    CHECK(DS_FIELD_R(u32, gx_obj, 0x3A0) == 0x12345678u);
    CHECK(DS_MMIO_R32(DS_REG_MTX_MODE) == 2u);
    CHECK(DS_MMIO_R32(DS_REG_MTX_POP) == 1u);
    CHECK(g_mock_calls == 111); /* FlushBuffer(1) + MTX_Copy(10) + func_020cf528(100) */
    CHECK(g_mock_arg0 == DS_ADDR(data_027e02bc));
}

static void test_canary_vcalls(void) {
    ds_arena_reset();

    /* Register mock virtual targets at synthetic NDS addresses */
    ds_ptr vtbl_va   = 0x02170000u;
    ds_ptr fn08_va   = 0x020A0008u;
    ds_ptr fn0c_va   = 0x020A000Cu;
    ds_ptr fn30_va   = 0x020A0030u;
    ds_register_fn(fn08_va, (void *)mock_vcall_slot08);
    ds_register_fn(fn0c_va, (void *)mock_vcall_slot0c);
    ds_register_fn(fn30_va, (void *)mock_vcall_slot30);
    DS_FIELD_W(ds_ptr, vtbl_va, 0x08, fn08_va);
    DS_FIELD_W(ds_ptr, vtbl_va, 0x0c, fn0c_va);
    DS_FIELD_W(ds_ptr, vtbl_va, 0x30, fn30_va);

    /* 1. func_02001778 (M2C_FIELD + nested vtable call at slot 0x08) */
    g_mock_slot08 = 0;
    DS_FIELD_W(ds_ptr, DS_ADDR(data_021019f4), 0, vtbl_va);
    ds_ptr obj1 = 0x02171000u;
    s32 r1      = func_02001778(obj1, 0x1234, 0);
    CHECK((ds_ptr)r1 == obj1);
    CHECK(DS_FIELD_R(ds_ptr, obj1, 0) == DS_ADDR(data_020fcc68));
    CHECK(DS_FIELD_R(u32, obj1, 8) == 0x80000000u);
    CHECK(DS_FIELD_R(u16, obj1, 0xc) == 0x1234u);
    CHECK(DS_FIELD_R(u8, obj1, 0xe) == 0xFFu);
    CHECK(g_mock_slot08 == 1 && g_mock_arg0 == DS_ADDR(data_021019f4) && g_mock_arg1 == obj1);

    /* 2. func_02001990 (lowered .cpp vtable slots 0x08 and 0x0c) */
    g_mock_slot08 = 0;
    g_mock_slot0c = 0;
    DS_GLOBAL(s32, data_027e02a4) = 2;
    ds_ptr mgr_va                 = DS_ADDR(data_02101a64) + 2u * 0x38u;
    DS_FIELD_W(ds_ptr, mgr_va, 0, vtbl_va);
    ds_ptr owner = 0x02172000u;
    DS_FIELD_W(u32, owner, 8, 0x100000u);
    func_02001990(owner, 1);
    CHECK(g_mock_slot08 == 1 && g_mock_arg0 == mgr_va && g_mock_arg1 == owner);
    CHECK((DS_FIELD_R(u32, owner, 8) & 4u) == 4u);
    CHECK((DS_FIELD_R(u16, owner, 0x1a8) & 0x200u) == 0x200u);
    func_02001990(owner, 0);
    CHECK(g_mock_slot0c == 1 && g_mock_arg0 == mgr_va && g_mock_arg1 == owner);
    CHECK((DS_FIELD_R(u32, owner, 8) & 4u) == 0u);

    /* 3. func_02003ac4 (lowered .cpp vtable slot 0x30 + raw offsets) */
    g_mock_calls  = 0;
    g_mock_slot30 = 0;
    ds_ptr cbase  = 0x02173000u;
    ds_ptr item   = 0x02174000u;
    DS_FIELD_W(ds_ptr, cbase, 0, vtbl_va);
    DS_FIELD_W(u16, cbase, 0x374 * 2, 0x00fa);
    DS_FIELD_W(u16, cbase, 0x375 * 2, 0x0042);
    DS_FIELD_W(u16, cbase, 0x180, 0x000b);
    DS_FIELD_W(u16, cbase, 0x6e8, 0x0013);
    DS_FIELD_W(u8, cbase, 0x6f3, 0x77);
    DS_FIELD_W(u16, item, 0, 0x0099);
    g_mock_dad8_ret = item;
    func_02003ac4(cbase);
    CHECK(g_mock_slot30 == 1 && g_mock_slot30w == 0x0099u && g_mock_arg2 == 3);
    CHECK(DS_FIELD_R(u8, cbase, 0x6f3) == 0u);
    CHECK(g_mock_calls == 1100); /* func_0200c834(100) + func_02003b5c(1000) */
}

int main(void) {
    ds_arena_init();
    test_arena_and_stack();
    test_hw_div_sqrt();
    test_canary_plain_and_job();
    test_canary_mmio();
    test_canary_vcalls();
    ds_arena_shutdown();
    printf("ALL M1 CANARY TESTS PASSED (%d assertions)\n", g_tests_run);
    return 0;
}
