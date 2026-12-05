/* Converted from lsw2-cpp (func_0209fd70) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

static inline f64 ds_f64_from_bits(u32 lo, u32 hi) {
    union {
        u64 u;
        f64 d;
    } cvt;
    cvt.u = ((u64)hi << 32) | (u64)lo;
    return cvt.d;
}

ds_ptr func_0209fd70(ds_ptr arg0) {
    ds_ptr sp_mark = ds_stack_mark();
    ds_ptr tmp_va  = ds_stack_alloc(4u);
    ds_ptr d_va    = DS_ADDR(data_020ff9b4);
    s32 d0         = DS_FIELD_R(s32, d_va, 0u);
    s32 d4         = DS_FIELD_R(s32, d_va, 4u);
    s32 d8         = DS_FIELD_R(s32, d_va, 8u);
    u8 var_r3;
    ds_ptr temp_r1;

    DS_FIELD_W(s32, arg0, 0x28u, 0);
    DS_FIELD_W(s32, arg0, 0x2Cu, 0);
    DS_FIELD_W(s32, arg0, 0x30u, 0);
    DS_FIELD_W(s32, arg0, 0x34u, 0x1000);
    DS_FIELD_W(s32, arg0, 0x38u, 0x1000);
    DS_FIELD_W(s32, arg0, 0x3Cu, 0x1000);
    DS_FIELD_W(s16, arg0, 0x40u, 0);
    DS_FIELD_W(s16, arg0, 0x42u, 0);
    DS_FIELD_W(s16, arg0, 0x44u, 0);
    DS_FIELD_W(s8, arg0, 0x48u, 1);
    DS_FIELD_W(s8, arg0, 0x49u, 1);
    DS_FIELD_W(ds_ptr, arg0, 0u, DS_ADDR(data_020ffbcc));
    DS_FIELD_W(s8, arg0, 0x4Au, 1);
    func_020acd90(arg0 + 0x4Cu);
    DS_FIELD_W(s32, arg0, 0x1D0u, 0);
    DS_FIELD_W(s32, arg0, 0x1D4u, 0);
    DS_FIELD_W(s32, arg0, 0x1D8u, d0);
    DS_FIELD_W(s32, arg0, 0x1DCu, d4);
    DS_FIELD_W(s32, arg0, 0x1E0u, d8);
    DS_FIELD_W(s32, arg0, 0x1E4u, d0);
    DS_FIELD_W(s32, arg0, 0x1E8u, d4);
    DS_FIELD_W(s32, arg0, 0x1ECu, d8);
    DS_FIELD_W(s32, arg0, 0x1F0u, d0);
    DS_FIELD_W(s32, arg0, 0x1F4u, d4);
    DS_FIELD_W(s32, arg0, 0x1F8u, d8);
    DS_FIELD_W(s32, arg0, 0x200u, 0);
    DS_FIELD_W(s32, arg0, 0x204u, 0);
    DS_FIELD_W(s32, arg0, 0x20Cu, d0);
    DS_FIELD_W(s32, arg0, 0x210u, d4);
    DS_FIELD_W(s32, arg0, 0x214u, d8);
    DS_FIELD_W(s32, arg0, 0x218u, 0x1000);
    DS_FIELD_W(s32, arg0, 0x21Cu, 0);
    DS_FIELD_W(s32, arg0, 0x220u, 0);
    DS_FIELD_W(s32, arg0, 0x224u, d0);
    DS_FIELD_W(s32, arg0, 0x228u, d4);
    DS_FIELD_W(s32, arg0, 0x22Cu, d8);
    DS_FIELD_W(s32, arg0, 0x230u, d0);
    DS_FIELD_W(s32, arg0, 0x234u, d4);
    DS_FIELD_W(s32, arg0, 0x238u, d8);
    DS_FIELD_W(s8, arg0, 0x23Cu, 0);
    DS_FIELD_W(s8, arg0, 0x23Du, 1);
    DS_FIELD_W(s8, arg0, 0x23Eu, 1);
    DS_FIELD_W(s8, arg0, 0x23Fu, 1);
    DS_FIELD_W(s8, arg0, 0x240u, 1);
    DS_FIELD_W(s8, arg0, 0x241u, 0);
    DS_FIELD_W(s8, arg0, 0x242u, 0);
    DS_FIELD_W(s32, arg0, 0x244u, -0x64000);
    DS_FIELD_W(s32, arg0, 0x248u, 0x64000);
    DS_FIELD_W(s32, arg0, 0x24Cu, 0x1E000);
    DS_FIELD_W(s32, arg0, 0x250u, 0);
    DS_FIELD_W(s32, arg0, 0x254u, 0x18000);
    DS_FIELD_W(s32, arg0, 0x258u, 0x28000);
    DS_FIELD_W(s8, arg0, 0x25Cu, 0);
    DS_FIELD_W(s32, arg0, 0x260u, 0);
    DS_FIELD_W(s32, arg0, 0x264u, 0x1E000);
    DS_FIELD_W(s32, arg0, 0x268u, 0x1E000);
    DS_FIELD_W(s32, arg0, 0x26Cu, 0x1E000);
    DS_FIELD_W(s16, arg0, 0x270u, 0);
    DS_FIELD_W(s16, arg0, 0x272u, 0);
    DS_FIELD_W(s16, arg0, 0x274u, 0);
    DS_FIELD_W(s8, arg0, 0x278u, 0);
    DS_FIELD_W(s16, arg0, 0x27Au, 0x38E);
    /* ARM: 0x3ff26666_66666666 (1.15) */
    func_02007f24(tmp_va, ds_f64_from_bits(0x66666666u, 0x3FF26666u));
    DS_FIELD_W(s32, arg0, 0x27Cu, DS_FIELD_R(s32, tmp_va, 0u));
    DS_FIELD_W(s32, arg0, 0x280u, 0x1E000);
    DS_FIELD_W(s32, arg0, 0x284u, 0x1E000);
    DS_FIELD_W(s32, arg0, 0x288u, 0x3C000);
    DS_FIELD_W(s32, arg0, 0x28Cu, 0x5000);
    DS_FIELD_W(s8, arg0, 0x290u, 0);
    DS_FIELD_W(s8, arg0, 0x291u, 1);
    DS_FIELD_W(s8, arg0, 0x292u, 0);
    DS_FIELD_W(s8, arg0, 0x297u, 0);
    DS_FIELD_W(s8, arg0, 0x298u, 0);
    DS_FIELD_W(s32, arg0, 0x29Cu, d0);
    DS_FIELD_W(s32, arg0, 0x2A0u, d4);
    DS_FIELD_W(s32, arg0, 0x2A4u, d8);
    /* ARM: 0x00000000_00000000 (0.0) */
    func_02007f24(tmp_va, ds_f64_from_bits(0x00000000u, 0x00000000u));
    DS_FIELD_W(s32, arg0, 0x2A8u, DS_FIELD_R(s32, tmp_va, 0u));
    DS_FIELD_W(s32, arg0, 0x2ACu, 0);
    DS_FIELD_W(s32, arg0, 0x2B0u, 0);
    DS_FIELD_W(s32, arg0, 0x2B4u, 0);
    DS_FIELD_W(s32, arg0, 0x2B8u, 0);
    DS_FIELD_W(s32, arg0, 0x2BCu, 0);
    DS_FIELD_W(s32, arg0, 0x2C0u, 0x5000);
    DS_FIELD_W(s32, arg0, 0x2C4u, 0);
    DS_FIELD_W(s32, arg0, 0x2C8u, 0x5000);
    /* ARM: 0x3fd00000_00000000 (0.25) */
    func_02007f24(tmp_va, ds_f64_from_bits(0x00000000u, 0x3FD00000u));
    DS_FIELD_W(s32, arg0, 0x2CCu, DS_FIELD_R(s32, tmp_va, 0u));
    /* ARM: 0x3fc99999_a0000000 ((double)0.2f) */
    func_02007f24(tmp_va, ds_f64_from_bits(0xA0000000u, 0x3FC99999u));
    DS_FIELD_W(s32, arg0, 0x2D0u, DS_FIELD_R(s32, tmp_va, 0u));
    DS_FIELD_W(s8, arg0, 0x2D4u, 1);
    DS_FIELD_W(s32, arg0, 0x2D8u, 0x5000);
    DS_FIELD_W(s32, arg0, 0x2DCu, 0x1000);
    DS_FIELD_W(s32, arg0, 0x2E4u, 0x4000);
    DS_FIELD_W(s16, arg0, 0x2EAu, 0);
    DS_FIELD_W(s16, arg0, 0x2ECu, 0);
    DS_FIELD_W(s16, arg0, 0x2EEu, 0);
    DS_FIELD_W(s32, arg0, 0x2F4u, 0);
    DS_FIELD_W(s8, arg0, 0x2F8u, 0);
    DS_FIELD_W(s32, arg0, 0x2FCu, 0);
    DS_FIELD_W(s32, arg0, 0x300u, 0);
    DS_FIELD_W(s32, arg0, 0x304u, 0);
    DS_FIELD_W(s32, arg0, 0x308u, 0);
    DS_FIELD_W(s8, arg0, 0x30Cu, 3);
    DS_FIELD_W(s32, arg0, 0x310u, d0);
    DS_FIELD_W(s32, arg0, 0x314u, d4);
    DS_FIELD_W(s32, arg0, 0x318u, d8);
    DS_FIELD_W(s16, arg0, 0x31Cu, 0);
    DS_FIELD_W(s32, arg0, 0x320u, 0x2A000);
    DS_FIELD_W(s32, arg0, 0x324u, 0x6000);
    DS_FIELD_W(s32, arg0, 0x328u, 0x10000);
    DS_FIELD_W(s32, arg0, 0x330u, 0x1E000);
    DS_FIELD_W(s32, arg0, 0x334u, 0x46000);
    DS_FIELD_W(s32, arg0, 0x338u, 0x1000);
    DS_FIELD_W(s16, arg0, 0x33Cu, 0x38E);
    DS_FIELD_W(s32, arg0, 0x340u, 0x7000);
    DS_FIELD_W(s32, arg0, 0x344u, 0x14000);
    DS_FIELD_W(s32, arg0, 0x348u, -0x18000);
    DS_FIELD_W(s32, arg0, 0x34Cu, 0);
    DS_FIELD_W(s32, arg0, 0x350u, 0);
    DS_FIELD_W(s32, arg0, 0x354u, 0);
    DS_FIELD_W(s16, arg0, 0x358u, 0);
    DS_FIELD_W(s16, arg0, 0x35Au, 0);
    DS_FIELD_W(s16, arg0, 0x35Cu, 0);
    DS_FIELD_W(s8, arg0, 0x360u, 1);
    DS_FIELD_W(s32, arg0, 0x364u, 0x2000);
    DS_FIELD_W(s32, arg0, 0x368u, 0x1E000);
    DS_FIELD_W(s8, arg0, 0x36Cu, 0);
    DS_FIELD_W(s16, arg0, 0x36Eu, 0);
    DS_FIELD_W(s16, arg0, 0x370u, 0);
    DS_FIELD_W(s32, arg0, 0x374u, 0);
    DS_FIELD_W(s8, arg0, 0x378u, 1);
    DS_FIELD_W(s32, arg0, 0x37Cu, 0);
    DS_FIELD_W(s32, arg0, 0x380u, 0x5000);
    /* ARM: 0x3fe00000_00000000 (0.5) */
    func_02007f24(tmp_va, ds_f64_from_bits(0x00000000u, 0x3FE00000u));
    DS_FIELD_W(s32, arg0, 0x384u, DS_FIELD_R(s32, tmp_va, 0u));
    /* ARM: 0x40220000_00000000 (9.0) */
    func_02007f24(tmp_va, ds_f64_from_bits(0x00000000u, 0x40220000u));
    DS_FIELD_W(s32, arg0, 0x388u, DS_FIELD_R(s32, tmp_va, 0u));
    /* ARM: 0x3ff40000_00000000 (1.25) */
    func_02007f24(tmp_va, ds_f64_from_bits(0x00000000u, 0x3FF40000u));
    DS_FIELD_W(s32, arg0, 0x38Cu, DS_FIELD_R(s32, tmp_va, 0u));
    DS_FIELD_W(s16, arg0, 0x390u, 0);
    func_0205d6f8(arg0 + 0x394u, 0xA);
    DS_FIELD_W(s32, arg0, 0x3CCu, 0);
    DS_FIELD_W(s32, arg0, 0x3D0u, 0);
    DS_FIELD_W(s32, arg0, 0x3D4u, 0);
    DS_FIELD_W(s8, arg0, 0x3D8u, 0);
    DS_FIELD_W(s8, arg0, 0x3D9u, 0);
    for (var_r3 = 0u; var_r3 < 4u; var_r3++) {
        temp_r1 = arg0 + (u32)var_r3;
        DS_FIELD_W(s8, temp_r1, 0x208u, 3);
    }

    ds_stack_restore(sp_mark);
    return arg0;
}
