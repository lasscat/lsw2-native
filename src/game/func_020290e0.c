/* Converted from lsw2-cpp (func_020290e0) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_020290e0(ds_ptr arg0_va, s32 arg1, s32 arg2) {
    u16 *arg0 = (arg0_va != 0u) ? DS_PTR(u16, arg0_va) : NULL;
    ds_ptr sp_mark = ds_stack_mark();
    ds_ptr slot = ds_stack_alloc(4);
    ds_ptr sp0 = slot;
    ds_ptr sp2 = slot + 2;
    ds_ptr var_r1;

    if (arg2 != 0) {
        func_02029068(sp2, arg1, (ds_ptr) ((u32) arg2 + 0xB0u));
        var_r1 = sp2;
    } else {
        DS_FIELD_W(u16, sp0, 0, 0u);
        var_r1 = sp0;
    }
    *arg0 = DS_FIELD_R(u16, var_r1, 0);
    ds_stack_restore(sp_mark);
}
