/* Converted from lsw2-cpp (func_020084b0) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

enum {
    FX_ONE = 0x1000,
    FX_HALF = 0x800,
    FX_FRAC_BITS = 12
};

/* The transformed position is a local 3-word buffer whose DS address is passed
 * to func_01ffa958, so it is allocated in the DS scratch stack. */
void func_020084b0(ds_ptr owner_va, s32 unusedByte, s32 unusedType, ds_ptr req_va, ds_ptr xf) {
    ds_ptr t;
    ds_ptr result_va;
    ds_ptr mark;
    u8 slot = DS_FIELD_R(u8, req_va, 0xf);
    u8 flag = DS_FIELD_R(u8, req_va, 0xc);
    u8 active;
    s32 x, y, z;
    s32 vx, vy, vz;

    DS_UNUSED(unusedByte);
    DS_UNUSED(unusedType);

    t = DS_FIELD_R(ds_ptr, (u32)(owner_va + (u32)slot * 4u), 0x10);
    DS_FIELD_W(u8, t, 0x26, (u8)(flag != 0u ? 1u : 0u));
    active = DS_FIELD_R(u8, t, 0x26);
    if (active == 0u) {
        return;
    }

    if (DS_FIELD_R(u8, xf, 0x44) != 0u) {
        DS_FIELD_W(u8, xf, 0x45, 1);
        DS_FIELD_W(u8, xf, 0x44, 0);
        func_01ffa6f8(xf, xf + 0x3cu);
    }

    mark = ds_stack_mark();
    result_va = ds_stack_alloc(12);
    func_01ffa958(result_va, xf, req_va);

    x = DS_FIELD_R(s32, xf, 0x30);
    y = DS_FIELD_R(s32, xf, 0x34);
    z = DS_FIELD_R(s32, xf, 0x38);
    if (x != FX_ONE || y != FX_ONE || z != FX_ONE) {
        vx = DS_FIELD_R(s32, result_va, 0);
        vy = DS_FIELD_R(s32, result_va, 4);
        vz = DS_FIELD_R(s32, result_va, 8);
        DS_FIELD_W(s32, result_va, 0, (s32)(((s64)vx * x + FX_HALF) >> FX_FRAC_BITS));
        DS_FIELD_W(s32, result_va, 4, (s32)(((s64)vy * y + FX_HALF) >> FX_FRAC_BITS));
        DS_FIELD_W(s32, result_va, 8, (s32)(((s64)vz * z + FX_HALF) >> FX_FRAC_BITS));
    }

    DS_FIELD_W(s32, result_va, 0, DS_FIELD_R(s32, result_va, 0) + DS_FIELD_R(s32, xf, 0x24));
    DS_FIELD_W(s32, result_va, 4, DS_FIELD_R(s32, result_va, 4) + DS_FIELD_R(s32, xf, 0x28));
    DS_FIELD_W(s32, result_va, 8, DS_FIELD_R(s32, result_va, 8) + DS_FIELD_R(s32, xf, 0x2c));

    t = DS_FIELD_R(ds_ptr, (u32)(owner_va + (u32)slot * 4u), 0x10);
    if (t + 4u != result_va) {
        DS_FIELD_W(s32, t, 4, DS_FIELD_R(s32, result_va, 0));
        DS_FIELD_W(s32, t, 8, DS_FIELD_R(s32, result_va, 4));
        DS_FIELD_W(s32, t, 0xc, DS_FIELD_R(s32, result_va, 8));
    }
    ds_stack_restore(mark);
}
