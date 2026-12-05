/*
 * lsw2-native: Pure C11 Static Constructors & Helpers (M4.1).
 *
 * Implements:
 *   - All 40 game C++ static constructors (__sinit_020e4c60..__sinit_020e5b4c)
 *     referenced by ARM9_CTOR_START (0x020FCBA0), verified instruction-for-
 *     instruction against USA ARM9 binary (arm9.bin) and ../lsw2-cpp/src/auto/.
 *   - 5 tiny 0x020c08xx/09xx helpers used by __sinit_020e5988.
 *   - func_020e4858 (__destroy_new_array).
 *   - ds_fn_table_register_ctors() registering all 40 ctors, 6 helpers, and
 *     the 7 in-game array-element constructors invoked via func_020e46bc.
 */
#include "ds_compat.h"
#include "ds_fn_table.h"
#include "game_protos.h"

/* --------------------------------------------------------------------------
 * C++ Array Teardown Helper (0x020e4858) & 0x020c08xx/09xx Ctor Helpers
 * -------------------------------------------------------------------------- */

void func_020e4858(ds_ptr arg0, s32 arg1, s32 arg2, s32 arg3) {
    if (arg0 == 0u) {
        return;
    }
    if (arg3 != 0) {
        func_020e476c((s32)arg0, DS_FIELD_R(s32, arg0, -4), arg1, arg3);
    }
    func_0205e860((s32)(arg0 - (u32)arg2));
}

void func_020c08a8(ds_ptr arg0) {
    DS_FIELD_W(s32, arg0, 0x24u, 0);
    DS_FIELD_W(s32, arg0, 0x28u, 0);
    DS_FIELD_W(s32, arg0, 0x2Cu, 0);
    DS_FIELD_W(s32, arg0, 0x30u, 0x1000);
    DS_FIELD_W(s32, arg0, 0x34u, 0x1000);
    DS_FIELD_W(s32, arg0, 0x38u, 0x1000);
    DS_FIELD_W(s16, arg0, 0x3Cu, 0);
    DS_FIELD_W(s16, arg0, 0x3Eu, 0);
    DS_FIELD_W(s16, arg0, 0x40u, 0);
    DS_FIELD_W(s8, arg0, 0x44u, 1);
    DS_FIELD_W(s8, arg0, 0x45u, 1);
    DS_FIELD_W(s32, arg0, 0x54u, 0);
    DS_FIELD_W(s32, arg0, 0x58u, 0);
    DS_FIELD_W(s32, arg0, 0x5Cu, 0);
    DS_FIELD_W(s32, arg0, 0x60u, 0);
    DS_FIELD_W(s32, arg0, 0x64u, 0);
    DS_FIELD_W(s32, arg0, 0x68u, 0);
    DS_FIELD_W(s32, arg0, 0x6Cu, 0);
    DS_FIELD_W(s32, arg0, 0x70u, 0);
    DS_FIELD_W(s32, arg0, 0x74u, 0);
    DS_FIELD_W(s32, arg0, 0x78u, 0);
}

void func_020c090c(void) {
}

s32 func_020c0910(s32 arg0) {
    func_020e47fc(arg0, 0x41, 0x98, (s32)DS_ADDR(func_020c090c));
    return arg0;
}

void func_020c0934(ds_ptr arg0) {
    DS_FIELD_W(s32, arg0, 0u, 0);
}

void func_020c0940(ds_ptr arg0) {
    DS_FIELD_W(s32, arg0, 8u, 0);
    DS_FIELD_W(s32, arg0, 0xCu, 0);
}

/* --------------------------------------------------------------------------
 * 40 Static Initializers (__sinit_020e4c60 .. __sinit_020e5b4c)
 * -------------------------------------------------------------------------- */

/* [00] 0x020e4c60 */
void __sinit_020e4c60(void) {
    enum {
        DTCM_OBJ_027E0308  = 0x027e0308u,
        DTCM_NODE_027E02FC = 0x027e02fcu
    };
    func_0205d6f8(DTCM_OBJ_027E0308, 10);
    __register_global_object((s32)DTCM_OBJ_027E0308, (s32)DS_ADDR(func_0205d72c), DTCM_NODE_027E02FC);

    func_020e46bc(DS_ADDR(data_021019f4), 2u, 0x38u, DS_ADDR(func_0200fe3c), DS_ADDR(func_0205d72c));
    __register_global_object(0, (s32)DS_ADDR(func_0200fe4c), DS_ADDR(data_021019e8));

    func_020e46bc(DS_ADDR(data_02101a64), 2u, 0x38u, DS_ADDR(func_0200fe3c), DS_ADDR(func_0205d72c));
    __register_global_object(0, (s32)DS_ADDR(func_0200fe70), DS_ADDR(data_021019dc));
}

/* [01] 0x020e4d04 */
void __sinit_020e4d04(void) {
    func_0205d6f8(DS_ADDR(data_02101ae4), 10);
    __register_global_object((s32)DS_ADDR(data_02101ae4), (s32)DS_ADDR(func_020199bc), DS_ADDR(data_02101ad8));
}

/* [02] 0x020e4d34 */
void __sinit_020e4d34(void) {
    ds_ptr base = DS_ADDR(data_020fdbb0);
    DS_FIELD_W(s32, base, 8u, 0x40000);
    DS_FIELD_W(u16, base, 0u, 0x1555u);
    DS_FIELD_W(s32, base, 4u, 0x40000);
}

/* [03] 0x020e4d58 */
void __sinit_020e4d58(void) {
    func_0205e1a0(DS_ADDR(data_02101b38), 0xA);
    __register_global_object((s32)DS_ADDR(data_02101b38), (s32)DS_ADDR(func_0205e1dc), DS_ADDR(data_02101b2c));
}

/* [04] 0x020e4d88 */
void __sinit_020e4d88(void) {
    enum {
        DIST_10  = 10 << 12,
        DIST_30  = 30 << 12,
        DIST_60  = 60 << 12,
        DIST_70  = 70 << 12,
        DIST_100 = 100 << 12,
        DIST_150 = 150 << 12
    };
    static const s32 rows[11][3] = {
        { DIST_30, DIST_60,  DIST_100 },
        { DIST_30, DIST_70,  DIST_150 },
        { DIST_30, DIST_70,  DIST_150 },
        { DIST_30, DIST_60,  DIST_100 },
        { DIST_10, DIST_100, DIST_150 },
        { DIST_30, DIST_60,  DIST_100 },
        { DIST_30, DIST_100, DIST_150 },
        { DIST_30, DIST_100, DIST_150 },
        { DIST_30, DIST_100, DIST_150 },
        { DIST_30, DIST_70,  DIST_150 },
        { DIST_30, DIST_100, DIST_150 },
    };
    ds_ptr base = DS_ADDR(data_020fdc48) + 0x18u;
    for (u32 i = 0u; i < 11u; i++) {
        ds_ptr row = base + i * 20u;
        DS_FIELD_W(s32, row, 0u, rows[i][0]);
        DS_FIELD_W(s32, row, 4u, rows[i][1]);
        DS_FIELD_W(s32, row, 8u, rows[i][2]);
    }
}

/* [05] 0x020e4e34 */
void __sinit_020e4e34(void) {
    func_02007f24(DS_ADDR(data_020fdd60), 0.6);
    DS_GLOBAL(s32, data_02101b70) = 0x1000;
}

/* [06] 0x020e4e64 */
void __sinit_020e4e64(void) {
    ds_ptr base = DS_ADDR(data_020fe1cc);
    DS_FIELD_W(s32, base, 8u,  0x10000);
    DS_FIELD_W(s32, base, 0u,  0x60000);
    DS_FIELD_W(s32, base, 4u,  0x60000);
    DS_FIELD_W(s32, base, 20u, 0xC000);
    DS_FIELD_W(s32, base, 16u, 0x20000);
    DS_FIELD_W(s32, base, 12u, 0x1333);
}

/* [07] 0x020e4ea0 */
void __sinit_020e4ea0(void) {
    ds_ptr base = DS_ADDR(data_020fe208);
    DS_FIELD_W(s32, base, 0u, 0x2000);
    DS_FIELD_W(s32, base, 4u, 0x333);
    DS_FIELD_W(s32, base, 8u, 0x333 << 2);
}

/* [08] 0x020e4ec8 */
void __sinit_020e4ec8(void) {
    *DS_PTR(s32, 0x027e022cu) = 8;
}

/* [09] 0x020e4edc */
void __sinit_020e4edc(void) {
    ds_ptr base = DS_ADDR(data_020fe498);
    DS_FIELD_W(s32, base, 0u, 0x333);
    DS_FIELD_W(s32, base, 4u, 16);
}

/* [10] 0x020e4efc */
void __sinit_020e4efc(void) {
    DS_GLOBAL(s32, data_020fe4bc) = 0x80;
}

/* [11] 0x020e4f10 */
void __sinit_020e4f10(void) {
    func_020e46bc(DS_ADDR(data_02101bb8), 8u, 0x38u, DS_ADDR(func_02054124), 0u);
}

/* [12] 0x020e4f3c */
void __sinit_020e4f3c(void) {
    func_0206549c(DS_ADDR(data_02101d8c));
    __register_global_object((s32)DS_ADDR(data_02101d8c), (s32)DS_ADDR(func_020654a8), DS_ADDR(data_02101d80));
}

/* [13] 0x020e4f68 */
void __sinit_020e4f68(void) {
    func_020e46bc(DS_ADDR(data_02101dcc), 2u, 24u, DS_ADDR(func_02055954), DS_ADDR(func_02055e70));
    __register_global_object(0, (s32)DS_ADDR(func_02055e74), DS_ADDR(data_02101dc0));
}

/* [14] 0x020e4fb0 */
void __sinit_020e4fb0(void) {
    func_0205ce1c(DS_ADDR(data_021027f8));
}

/* [15] 0x020e4fc4 */
void __sinit_020e4fc4(void) {
    func_0205ebe8(DS_ADDR(data_02102900));
    __register_global_object((s32)DS_ADDR(data_02102900), (s32)DS_ADDR(func_0205ec48), DS_ADDR(data_021028e8));
    func_0206b74c(DS_ADDR(data_021029e0));
    __register_global_object((s32)DS_ADDR(data_021029e0), (s32)DS_ADDR(func_0206b810), DS_ADDR(data_021028f4));
}

/* [16] 0x020e5014 */
void __sinit_020e5014(void) {
    enum {
        DTCM_OBJ_027E03A0  = 0x027e03a0u,
        DTCM_NODE_027E0394 = 0x027e0394u
    };
    func_02060fe4(DTCM_OBJ_027E03A0);
    __register_global_object((s32)DTCM_OBJ_027E03A0, (s32)DS_ADDR(func_020610bc), DTCM_NODE_027E0394);
}

/* [17] 0x020e5040 */
void __sinit_020e5040(void) {
    func_02062778((s32)DS_ADDR(data_021042d4));
    __register_global_object((s32)DS_ADDR(data_021042d4), (s32)DS_ADDR(func_020627b0), DS_ADDR(data_021042c8));
}

/* [18] 0x020e506c */
void __sinit_020e506c(void) {
    func_020e46bc(DS_ADDR(data_021043c4), 10u, 10u, DS_ADDR(func_02063b38), 0u);
}

/* [19] 0x020e5098 */
void __sinit_020e5098(void) {
    func_02063b50(DS_ADDR(data_02104434));
    __register_global_object((s32)DS_ADDR(data_02104434), (s32)DS_ADDR(func_02064564), DS_ADDR(data_02104428));
}

/* [20] 0x020e50c4 */
void __sinit_020e50c4(void) {
    func_02064578(DS_ADDR(data_021044a4));
    __register_global_object((s32)DS_ADDR(data_021044a4), (s32)DS_ADDR(func_02064a30), DS_ADDR(data_02104498));
}

/* [21] 0x020e50f0 */
void __sinit_020e50f0(void) {
    func_020680d4(0x027e0864u);
}

/* [22] 0x020e5104 */
void __sinit_020e5104(void) {
    ds_ptr p0 = DS_ADDR(data_020ff024);
    ds_ptr p1 = DS_ADDR(data_020ff028);
    ds_ptr p2 = DS_ADDR(data_020ff030);

    DS_FIELD_W(u16, p0, 8u,  2u);
    DS_FIELD_W(u16, p0, 10u, 8u);
    DS_FIELD_W(u16, p2, 0u,  27u);
    DS_FIELD_W(u16, p2, 2u,  8u);

    DS_FIELD_W(u8, p0, 0u, 0u);
    DS_FIELD_W(u8, p0, 1u, 0u);
    DS_FIELD_W(u8, p0, 2u, 3u);
    DS_FIELD_W(u8, p0, 3u, 6u);

    DS_FIELD_W(u8, p1, 0u, 3u);
    DS_FIELD_W(u8, p1, 1u, 0u);
    DS_FIELD_W(u8, p1, 2u, 6u);
    DS_FIELD_W(u8, p1, 3u, 6u);
}

/* [23] 0x020e5168 */
void __sinit_020e5168(void) {
    static const f64 vals[16] = {
        0.05, 0.2, 1.0, 2.0,
        2.0,  1.1, 2.0, 2.0,
        2.0,  2.0, 2.5, 2.0,
        3.0,  1.5, 2.0, 2.0,
    };
    ds_ptr base = DS_ADDR(data_020ff05c);
    for (u32 i = 0u; i < 16u; i++) {
        func_02007f24(base + i * 12u, vals[i]);
    }
}

/* [24] 0x020e535c */
void __sinit_020e535c(void) {
    func_0207c448();
    __register_global_object((s32)DS_ADDR(data_02104d5c), (s32)DS_ADDR(func_0207c44c), DS_ADDR(data_02104d50));
}

/* [25] 0x020e5388 */
void __sinit_020e5388(void) {
    ds_ptr base = DS_ADDR(data_020ff2c0);

    DS_FIELD_W(s32, base, 20u, 0xB000);
    DS_FIELD_W(s32, base, 24u, 0x6000);
    DS_FIELD_W(s32, base, 28u, 0x7000);
    DS_FIELD_W(s32, base, 32u, 0x8000);
    DS_FIELD_W(s32, base, 36u, 0x6000);

    DS_FIELD_W(u16, base, 0u, 8u);
    DS_FIELD_W(u16, base, 2u, 5u);

    DS_FIELD_W(u16, DS_ADDR(data_020ff2c4), 0u, 8u);
    DS_FIELD_W(u16, DS_ADDR(data_020ff2c4), 2u, 21u);
    DS_FIELD_W(u16, DS_ADDR(data_020ff2c8), 0u, 17u);
    DS_FIELD_W(u16, DS_ADDR(data_020ff2c8), 2u, 19u);
    DS_FIELD_W(u16, DS_ADDR(data_020ff2cc), 0u, 22u);
    DS_FIELD_W(u16, DS_ADDR(data_020ff2cc), 2u, 19u);
    DS_FIELD_W(u16, DS_ADDR(data_020ff2d0), 0u, 27u);
    DS_FIELD_W(u16, DS_ADDR(data_020ff2d0), 2u, 19u);

    DS_FIELD_W(u16, base, 40u, 1u);
    DS_FIELD_W(u16, base, 42u, 5u);

    DS_FIELD_W(u16, DS_ADDR(data_020ff2ec), 0u, 1u);
    DS_FIELD_W(u16, DS_ADDR(data_020ff2ec), 2u, 8u);
    DS_FIELD_W(u16, DS_ADDR(data_020ff2f0), 0u, 1u);
    DS_FIELD_W(u16, DS_ADDR(data_020ff2f0), 2u, 11u);
    DS_FIELD_W(u16, DS_ADDR(data_020ff2f4), 0u, 1u);
    DS_FIELD_W(u16, DS_ADDR(data_020ff2f4), 2u, 14u);
    DS_FIELD_W(u16, DS_ADDR(data_020ff2f8), 0u, 1u);
    DS_FIELD_W(u16, DS_ADDR(data_020ff2f8), 2u, 17u);
    DS_FIELD_W(u16, DS_ADDR(data_020ff2fc), 0u, 1u);
    DS_FIELD_W(u16, DS_ADDR(data_020ff2fc), 2u, 20u);

    DS_FIELD_W(u8, base, 64u, 0u);
    DS_FIELD_W(u8, base, 65u, 24u);
    DS_FIELD_W(u8, base, 66u, 3u);
    DS_FIELD_W(u8, base, 67u, 3u);

    DS_FIELD_W(u8, DS_ADDR(data_020ff304), 0u, 6u);
    DS_FIELD_W(u8, DS_ADDR(data_020ff304), 1u, 24u);
    DS_FIELD_W(u8, DS_ADDR(data_020ff304), 2u, 3u);
    DS_FIELD_W(u8, DS_ADDR(data_020ff304), 3u, 3u);

    DS_FIELD_W(u8, DS_ADDR(data_020ff308), 0u, 12u);
    DS_FIELD_W(u8, DS_ADDR(data_020ff308), 1u, 24u);
    DS_FIELD_W(u8, DS_ADDR(data_020ff308), 2u, 3u);
    DS_FIELD_W(u8, DS_ADDR(data_020ff308), 3u, 3u);

    DS_FIELD_W(u8, DS_ADDR(data_020ff30c), 0u, 18u);
    DS_FIELD_W(u8, DS_ADDR(data_020ff30c), 1u, 24u);
    DS_FIELD_W(u8, DS_ADDR(data_020ff30c), 2u, 3u);
    DS_FIELD_W(u8, DS_ADDR(data_020ff30c), 3u, 3u);

    DS_FIELD_W(u8, DS_ADDR(data_020ff310), 0u, 24u);
    DS_FIELD_W(u8, DS_ADDR(data_020ff310), 1u, 24u);
    DS_FIELD_W(u8, DS_ADDR(data_020ff310), 2u, 3u);
    DS_FIELD_W(u8, DS_ADDR(data_020ff310), 3u, 3u);

    DS_FIELD_W(u8, DS_ADDR(data_020ff314), 0u, 0u);
    DS_FIELD_W(u8, DS_ADDR(data_020ff314), 1u, 27u);
    DS_FIELD_W(u8, DS_ADDR(data_020ff314), 2u, 3u);
    DS_FIELD_W(u8, DS_ADDR(data_020ff314), 3u, 3u);
}

/* [26] 0x020e5528 */
void __sinit_020e5528(void) {
    func_02085658(DS_ADDR(data_02104d90));
    __register_global_object((s32)DS_ADDR(data_02104d90), (s32)DS_ADDR(func_0208724c), DS_ADDR(data_02104d84));
}

/* [27] 0x020e5554 */
void __sinit_020e5554(void) {
    ds_ptr base = DS_ADDR(data_020ff490);
    DS_FIELD_W(s32, base, 8u,  0);
    DS_FIELD_W(s32, base, 12u, 0);
    func_02007f24(base + 28u, 0.1);
    DS_FIELD_W(s32, base, 32u, 0);
    func_02007f24(base + 48u, 0.1);
    DS_FIELD_W(s32, base, 52u, 0);
}

/* [28] 0x020e55c8 */
void __sinit_020e55c8(void) {
    func_02090a14(DS_ADDR(data_0210930c));
    __register_global_object((s32)DS_ADDR(data_0210930c), (s32)DS_ADDR(func_02093ef4), DS_ADDR(data_02109300));
}

/* [29] 0x020e55f4 */
void __sinit_020e55f4(void) {
    ds_ptr base = DS_ADDR(data_020ff7d8);
    DS_FIELD_W(s32, base, 0u,  0x82000);
    DS_FIELD_W(s32, base, 8u,  0x5A000);
    DS_FIELD_W(s32, base, 16u, 0x1E000);
    DS_FIELD_W(s32, base, 24u, 0x3C000);
    DS_FIELD_W(s32, base, 32u, 0x5A000);
    DS_FIELD_W(s32, base, 40u, 0x6E000);
    DS_FIELD_W(s32, base, 48u, 0x32000);
}

/* [30] 0x020e5634 */
void __sinit_020e5634(void) {
    static const f64 vals[12] = {
        0.3, 0.6, 0.75, 2.0,
        0.3, 0.6, 0.2,  2.0,
        0.3, 1.0, 0.0,  2.0,
    };
    ds_ptr base = DS_ADDR(data_020ff820);
    for (u32 i = 0u; i < 12u; i++) {
        func_02007f24(base + i * 4u, vals[i]);
    }
}

/* [31] 0x020e57ac */
void __sinit_020e57ac(void) {
    func_02007f24(DS_ADDR(data_020ff9ac), (f64)3.1415927f);
    DS_FIELD_W(s32, DS_ADDR(data_020ff9a0), 8u, 0);
    func_02007f24(DS_ADDR(data_020ff9a4), 0.5);
    DS_FIELD_W(s32, DS_ADDR(data_020ff9a0), 0u, 0x1000);
}

/* [32] 0x020e57fc */
void __sinit_020e57fc(void) {
    ds_ptr guards = DS_ADDR(data_02109c74);
    ds_ptr dst    = DS_ADDR(data_020ff9b0);

    u32 g0 = DS_FIELD_R(u32, guards, 0u);
    if ((g0 & 1u) == 0u) {
        s32 q = FX_Div(0x7FFFFFFF, 0x3000);
        s32 s = FX_Sqrt(q);
        DS_FIELD_W(s32, dst, 0u, s - 0x20000);
        DS_FIELD_W(u32, guards, 0u, g0 | 1u);
    }

    u32 g1 = DS_FIELD_R(u32, guards, 4u);
    if ((g1 & 1u) == 0u) {
        DS_FIELD_W(s32, dst, 4u,  0);
        DS_FIELD_W(s32, dst, 8u,  0);
        DS_FIELD_W(s32, dst, 12u, 0);
        DS_FIELD_W(u32, guards, 4u, g1 | 1u);
    }
}

/* [33] 0x020e5888 */
void __sinit_020e5888(void) {
    ds_ptr cfg = DS_ADDR(data_020ffbc4);
    DS_FIELD_W(s32, cfg, 16u, 0x28000);
    DS_FIELD_W(s32, cfg, 20u, 0x50000);
    DS_FIELD_W(s32, cfg, 24u, 0xA0000);
    DS_FIELD_W(s32, cfg, 28u, 0x14000);
    DS_FIELD_W(s32, cfg, 32u, 0xA000);

    func_0209fd70(DS_ADDR(data_02109c88));
    __register_global_object((s32)DS_ADDR(data_02109c88), (s32)DS_ADDR(func_020aaee8), DS_ADDR(data_02109c7c));
}

/* [34] 0x020e58e4 */
void __sinit_020e58e4(void) {
    func_020abbc0(DS_ADDR(data_0210a07c));
    __register_global_object((s32)DS_ADDR(data_0210a07c), (s32)DS_ADDR(func_020abbd8), DS_ADDR(data_0210a070));
    func_020abde8(DS_ADDR(data_0210a0b4));
    __register_global_object((s32)DS_ADDR(data_0210a0b4), (s32)DS_ADDR(func_020abe00), DS_ADDR(data_0210a064));
}

/* [35] 0x020e5934 */
void __sinit_020e5934(void) {
    func_020abf4c(0x027e0874u);
}

/* [36] 0x020e5948 */
void __sinit_020e5948(void) {
    func_020b34f0(0x027e0bd0u);
}

/* [37] 0x020e595c */
void __sinit_020e595c(void) {
    func_020b9a60(DS_ADDR(data_0210db30));
    __register_global_object((s32)DS_ADDR(data_0210db30), (s32)DS_ADDR(func_020b9a9c), DS_ADDR(data_0210db24));
}

/* [38] 0x020e5988 */
void __sinit_020e5988(void) {
    ds_ptr pool1 = DS_ADDR(data_0210f0f4);
    ds_ptr mgr   = DS_ADDR(data_0210e1ec);
    ds_ptr pool2 = DS_ADDR(data_0210e4f8);

    func_020e46bc(pool1, 65u, 152u, DS_ADDR(func_020c08a8), DS_ADDR(func_020c090c));
    for (u32 i = 0u; i < 63u; i++) {
        DS_FIELD_W(ds_ptr, pool1 + i * 152u, 144u, pool1 + (i + 1u) * 152u);
    }

    DS_FIELD_W(ds_ptr, pool1 + 0x2000u, 1528u, 0u);
    DS_FIELD_W(ds_ptr, pool1 + 0x2000u, 1680u, 0u);
    DS_FIELD_W(ds_ptr, pool1 + 0x2000u, 1684u, 0u);
    DS_FIELD_W(ds_ptr, pool1 + 0x2000u, 1688u, 0u);
    DS_FIELD_W(ds_ptr, pool1 + 0x2000u, 1692u, 0u);
    DS_FIELD_W(ds_ptr, pool1 + 0x2000u, 1696u, pool1 + 0x2600u);
    DS_FIELD_W(ds_ptr, pool1 + 0x2000u, 1700u, pool1);

    __register_global_object((s32)pool1, (s32)DS_ADDR(func_020c0910), mgr);

    for (u32 i = 0u; i < 39u; i++) {
        DS_FIELD_W(ds_ptr, pool2 + i * 12u, 4u, pool2 + (i + 1u) * 12u);
    }

    DS_FIELD_W(ds_ptr, mgr, 1252u, 0u);
    DS_FIELD_W(ds_ptr, mgr, 1264u, 0u);
    DS_FIELD_W(ds_ptr, mgr, 1268u, 0u);
    DS_FIELD_W(ds_ptr, mgr, 1272u, 0u);
    DS_FIELD_W(ds_ptr, mgr, 1276u, 0u);
    DS_FIELD_W(ds_ptr, mgr, 1280u, DS_ADDR(data_0210e6d8));
    DS_FIELD_W(ds_ptr, mgr, 1284u, pool2);

    func_020e46bc(DS_ADDR(data_0210e1f8), 64u, 4u,  DS_ADDR(func_020c0934), 0u);
    func_020e46bc(DS_ADDR(data_0210e2f8), 64u, 4u,  DS_ADDR(func_020c0934), 0u);
    func_020e46bc(DS_ADDR(data_0210e6f4), 64u, 12u, DS_ADDR(func_020bd520), 0u);
    func_020e46bc(DS_ADDR(data_0210e9f4), 64u, 12u, DS_ADDR(func_020bd520), 0u);
    func_020e46bc(DS_ADDR(data_0210ecf4), 64u, 16u, DS_ADDR(func_020c0940), 0u);
    func_020e46bc(DS_ADDR(data_0210e3f8), 64u, 4u,  DS_ADDR(func_020c0934), 0u);
}

/* [39] 0x020e5b4c */
void __sinit_020e5b4c(void) {
    ds_ptr pool1    = DS_ADDR(data_0211179c);
    ds_ptr pool1_hi = DS_ADDR(data_02111f50);
    ds_ptr vtable   = DS_ADDR(data_021012c4);
    ds_ptr pool2    = DS_ADDR(data_02111f60);
    ds_ptr pool2_hi = DS_ADDR(data_02112474);
    ds_ptr list3    = DS_ADDR(data_02112484);
    ds_ptr list3_hi = DS_ADDR(sRootListInitialized);

    for (ds_ptr p = pool1; p < pool1_hi; p += 116u) {
        DS_FIELD_W(ds_ptr, p, 0u,  vtable);
        DS_FIELD_W(u32,    p, 60u, 0u);
        DS_FIELD_W(u32,    p, 64u, 0u);
        for (ds_ptr q = p + 80u; q < p + 104u; q += 12u) {
            DS_FIELD_W(u32, q, 0u, 0u);
            DS_FIELD_W(u32, q, 4u, 0u);
            DS_FIELD_W(u32, q, 8u, 0u);
        }
    }

    for (u32 i = 0u; i < 15u; i++) {
        DS_FIELD_W(ds_ptr, pool1 + i * 116u, 108u, pool1 + (i + 1u) * 116u);
    }

    DS_FIELD_W(u32,    pool1, 1848u, 0u);
    DS_FIELD_W(u32,    pool1, 1964u, 0u);
    DS_FIELD_W(u32,    pool1, 1968u, 0u);
    DS_FIELD_W(u32,    pool1, 1972u, 0u);
    DS_FIELD_W(u32,    pool1, 1976u, 0u);
    DS_FIELD_W(ds_ptr, pool1, 1980u, DS_ADDR(data_02111edc));
    DS_FIELD_W(ds_ptr, pool1, 1984u, pool1);

    for (ds_ptr p = pool2; p < pool2_hi; p += 20u) {
        DS_FIELD_W(u32, p, 4u, 0u);
    }

    for (u32 i = 0u; i < 63u; i++) {
        DS_FIELD_W(ds_ptr, pool1 + i * 20u, 2000u, pool2 + (i + 1u) * 20u);
    }

    DS_FIELD_W(u32,    pool1, 3260u, 0u);
    DS_FIELD_W(u32,    pool1, 3280u, 0u);
    DS_FIELD_W(u32,    pool1, 3284u, 0u);
    DS_FIELD_W(u32,    pool1, 3288u, 0u);
    DS_FIELD_W(u32,    pool1, 3292u, 0u);
    DS_FIELD_W(ds_ptr, pool1, 3296u, DS_ADDR(data_02112460));
    DS_FIELD_W(ds_ptr, pool1, 3300u, pool2);

    for (ds_ptr p = list3; p < list3_hi; p += 12u) {
        DS_FIELD_W(u32, p, 0u, 0u);
        DS_FIELD_W(u32, p, 4u, 0u);
        DS_FIELD_W(u32, p, 8u, 0u);
    }
}

/* --------------------------------------------------------------------------
 * Static Constructor & Helper Registration
 * -------------------------------------------------------------------------- */

void ds_fn_table_register_ctors(void) {
    /* 40 static constructors from ARM9_CTOR_START */
    ds_register_fn(DS_ADDR(__sinit_020e4c60), (void *)__sinit_020e4c60);
    ds_register_fn(DS_ADDR(__sinit_020e4d04), (void *)__sinit_020e4d04);
    ds_register_fn(DS_ADDR(__sinit_020e4d34), (void *)__sinit_020e4d34);
    ds_register_fn(DS_ADDR(__sinit_020e4d58), (void *)__sinit_020e4d58);
    ds_register_fn(DS_ADDR(__sinit_020e4d88), (void *)__sinit_020e4d88);
    ds_register_fn(DS_ADDR(__sinit_020e4e34), (void *)__sinit_020e4e34);
    ds_register_fn(DS_ADDR(__sinit_020e4e64), (void *)__sinit_020e4e64);
    ds_register_fn(DS_ADDR(__sinit_020e4ea0), (void *)__sinit_020e4ea0);
    ds_register_fn(DS_ADDR(__sinit_020e4ec8), (void *)__sinit_020e4ec8);
    ds_register_fn(DS_ADDR(__sinit_020e4edc), (void *)__sinit_020e4edc);
    ds_register_fn(DS_ADDR(__sinit_020e4efc), (void *)__sinit_020e4efc);
    ds_register_fn(DS_ADDR(__sinit_020e4f10), (void *)__sinit_020e4f10);
    ds_register_fn(DS_ADDR(__sinit_020e4f3c), (void *)__sinit_020e4f3c);
    ds_register_fn(DS_ADDR(__sinit_020e4f68), (void *)__sinit_020e4f68);
    ds_register_fn(DS_ADDR(__sinit_020e4fb0), (void *)__sinit_020e4fb0);
    ds_register_fn(DS_ADDR(__sinit_020e4fc4), (void *)__sinit_020e4fc4);
    ds_register_fn(DS_ADDR(__sinit_020e5014), (void *)__sinit_020e5014);
    ds_register_fn(DS_ADDR(__sinit_020e5040), (void *)__sinit_020e5040);
    ds_register_fn(DS_ADDR(__sinit_020e506c), (void *)__sinit_020e506c);
    ds_register_fn(DS_ADDR(__sinit_020e5098), (void *)__sinit_020e5098);
    ds_register_fn(DS_ADDR(__sinit_020e50c4), (void *)__sinit_020e50c4);
    ds_register_fn(DS_ADDR(__sinit_020e50f0), (void *)__sinit_020e50f0);
    ds_register_fn(DS_ADDR(__sinit_020e5104), (void *)__sinit_020e5104);
    ds_register_fn(DS_ADDR(__sinit_020e5168), (void *)__sinit_020e5168);
    ds_register_fn(DS_ADDR(__sinit_020e535c), (void *)__sinit_020e535c);
    ds_register_fn(DS_ADDR(__sinit_020e5388), (void *)__sinit_020e5388);
    ds_register_fn(DS_ADDR(__sinit_020e5528), (void *)__sinit_020e5528);
    ds_register_fn(DS_ADDR(__sinit_020e5554), (void *)__sinit_020e5554);
    ds_register_fn(DS_ADDR(__sinit_020e55c8), (void *)__sinit_020e55c8);
    ds_register_fn(DS_ADDR(__sinit_020e55f4), (void *)__sinit_020e55f4);
    ds_register_fn(DS_ADDR(__sinit_020e5634), (void *)__sinit_020e5634);
    ds_register_fn(DS_ADDR(__sinit_020e57ac), (void *)__sinit_020e57ac);
    ds_register_fn(DS_ADDR(__sinit_020e57fc), (void *)__sinit_020e57fc);
    ds_register_fn(DS_ADDR(__sinit_020e5888), (void *)__sinit_020e5888);
    ds_register_fn(DS_ADDR(__sinit_020e58e4), (void *)__sinit_020e58e4);
    ds_register_fn(DS_ADDR(__sinit_020e5934), (void *)__sinit_020e5934);
    ds_register_fn(DS_ADDR(__sinit_020e5948), (void *)__sinit_020e5948);
    ds_register_fn(DS_ADDR(__sinit_020e595c), (void *)__sinit_020e595c);
    ds_register_fn(DS_ADDR(__sinit_020e5988), (void *)__sinit_020e5988);
    ds_register_fn(DS_ADDR(__sinit_020e5b4c), (void *)__sinit_020e5b4c);

    /* 5 ctor helpers (0x020c08xx/09xx) + __destroy_new_array */
    ds_register_fn(DS_ADDR(func_020c08a8), (void *)func_020c08a8);
    ds_register_fn(DS_ADDR(func_020c090c), (void *)func_020c090c);
    ds_register_fn(DS_ADDR(func_020c0910), (void *)func_020c0910);
    ds_register_fn(DS_ADDR(func_020c0934), (void *)func_020c0934);
    ds_register_fn(DS_ADDR(func_020c0940), (void *)func_020c0940);
    ds_register_fn(DS_ADDR(func_020e4858), (void *)func_020e4858);

    /* 7 in-game array-element constructors invoked via func_020e46bc during ctors */
    ds_register_fn(DS_ADDR(func_0200fe3c), (void *)func_0200fe3c);
    ds_register_fn(DS_ADDR(func_02054124), (void *)func_02054124);
    ds_register_fn(DS_ADDR(func_02055954), (void *)func_02055954);
    ds_register_fn(DS_ADDR(func_02063b38), (void *)func_02063b38);
    ds_register_fn(DS_ADDR(func_020bd520), (void *)func_020bd520);
    ds_register_fn(DS_ADDR(func_02085640), (void *)func_02085640);
    ds_register_fn(DS_ADDR(func_02064f48), (void *)func_02064f48);
}
