/* Converted from lsw2-cpp (func_02090140) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_02090140(ds_ptr arg0, s32 arg1, s32 arg2) {
    ds_ptr sp0_mark = ds_stack_mark();
    ds_ptr sp0      = ds_stack_alloc(4);

    DS_FIELD_W(u32, sp0, 0, 0u);
    func_020900ec(arg0, arg1, arg2, sp0);
    DS_FIELD_W(s32, arg0, 0x3D4,
               (s32) (DS_FIELD_R(s32, arg0, 0x3D4) | (s32) DS_FIELD_R(u32, sp0, 0)));
    func_020901d0(arg0);
    ds_stack_restore(sp0_mark);
}
