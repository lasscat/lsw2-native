/* Converted from lsw2-cpp (func_0209017c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_0209017c(ds_ptr arg0, s32 arg1, s32 arg2) {
    ds_ptr mark   = ds_stack_mark();
    ds_ptr sp0_va = ds_stack_alloc((u32) sizeof(s32));
    s32 sp0;

    *DS_PTR(s32, sp0_va) = 0;
    func_020900ec(arg0, arg1, arg2, sp0_va);
    sp0 = *DS_PTR(s32, sp0_va);
    ds_stack_restore(mark);
    DS_FIELD_W(s32, arg0, 0x3D0, (s32) (DS_FIELD_R(s32, arg0, 0x3D0) & ~sp0));
    DS_FIELD_W(s32, arg0, 0x3D4, (s32) (DS_FIELD_R(s32, arg0, 0x3D4) & ~sp0));
    func_020901d0(arg0);
}
