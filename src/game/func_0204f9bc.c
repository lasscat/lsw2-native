/* Converted from lsw2-cpp (func_0204f9bc) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct {
    s32 x;
    s32 y;
    s32 z;} Vec3;

void func_0204f9bc(ds_ptr out, ds_ptr a1, ds_ptr a2_va, ds_ptr a3_va, s32 a4) {
    ds_ptr mark = ds_stack_mark();
    ds_ptr d_va = ds_stack_alloc((u32)sizeof(Vec3));
    s32 a2z = DS_FIELD_R(s32, a2_va, 8);
    s32 a3y = DS_FIELD_R(s32, a3_va, 4);
    s32 a2y = DS_FIELD_R(s32, a2_va, 4);
    s32 a3x = DS_FIELD_R(s32, a3_va, 0);
    s32 a3z = DS_FIELD_R(s32, a3_va, 8);
    s32 a2x = DS_FIELD_R(s32, a2_va, 0);
    s32 dy = a3y - a2y;
    s32 dx = a3x - a2x;
    s32 dz = a3z - a2z;

    DS_FIELD_W(s32, d_va, 0, dx);
    DS_FIELD_W(s32, d_va, 4, dy);
    DS_FIELD_W(s32, d_va, 8, dz);
    func_01ff97c4(out, a1, a2_va, d_va, a4);
    ds_stack_restore(mark);
}
