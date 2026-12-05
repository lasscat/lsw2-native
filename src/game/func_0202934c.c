/* Converted from lsw2-cpp (func_0202934c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_0202934c(ds_ptr arg0, ds_ptr arg1) {
    ds_ptr p;
    ds_ptr mark = ds_stack_mark();
    ds_ptr arr_va = ds_stack_alloc(12);

    if (arg1 != 0u) {
        p = arg1 + 0xB0;
    } else {
        DS_FIELD_W(s32, arr_va, 0, 0);
        DS_FIELD_W(s32, arr_va, 4, 0);
        DS_FIELD_W(s32, arr_va, 8, 0);
        p = arr_va;
    }
    DS_FIELD_W(s32, arg0, 0, DS_FIELD_R(s32, p, 0));
    DS_FIELD_W(s32, arg0, 4, DS_FIELD_R(s32, p, 4));
    DS_FIELD_W(s32, arg0, 8, DS_FIELD_R(s32, p, 8));
    ds_stack_restore(mark);
}
