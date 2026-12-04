/* Converted from lsw2-cpp (func_0208aedc) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_0208aedc(s32 arg0, s32 arg1) {
    ds_ptr sp_mark;
    ds_ptr sp0_va;
    ds_ptr temp_r4;

    if (arg1 == 0) {
        return;
    }
    sp_mark = ds_stack_mark();
    sp0_va = ds_stack_alloc(64u);
    temp_r4 = func_0208ad84((ds_ptr)arg0);
    func_0206672c(arg1, sp0_va);
    func_0208adb8(arg0, temp_r4, sp0_va);
    ds_stack_restore(sp_mark);
}
