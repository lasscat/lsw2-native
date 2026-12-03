/* Converted from lsw2-cpp (func_020290e0) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_020290e0(ds_ptr arg0_va, s32 arg1, s32 arg2) {
    u16 *arg0 = (arg0_va != 0u) ? DS_PTR(u16, arg0_va) : NULL;
    u16 sp2;
    u16 sp0;
    u16 *var_r1;

    if (arg2 != 0) {
        func_02029068(&sp2, arg1, arg2 + 0xB0);
        var_r1 = &sp2;
    } else {
        sp0    = 0;
        var_r1 = &sp0;
    }
    *arg0 = *var_r1;
}
