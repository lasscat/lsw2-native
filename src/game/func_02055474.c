/* Converted from lsw2-cpp (func_02055474) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

u32 func_02055474(ds_ptr arg0, ds_ptr arg1, ds_ptr arg2, u32 arg3) {
    ds_ptr sp_mark = ds_stack_mark();
    ds_ptr sp_buf = ds_stack_alloc(16u);
    ds_ptr spC_va = sp_buf + 0u;
    ds_ptr sp10_va = sp_buf + 4u;
    ds_ptr sp14_va = sp_buf + 8u;
    ds_ptr sp18_va = sp_buf + 12u;
    u32 ret;

    func_020552ac((s32)arg0, (s32)arg1, sp18_va, sp14_va, sp10_va, spC_va);
    ret = func_02055348(arg0, sp18_va, sp14_va, sp10_va, spC_va, arg2, arg3);
    ds_stack_restore(sp_mark);
    return ret;
}
