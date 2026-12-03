/* Converted from lsw2-cpp (func_0200af6c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_0200af6c(ds_ptr arg0_va, ds_ptr arg1_va) {
    s32 *arg0 = (arg0_va != 0u) ? DS_PTR(s32, arg0_va) : NULL;
    s32 *arg1 = (arg1_va != 0u) ? DS_PTR(s32, arg1_va) : NULL;
    s32 var_r1;

    *arg0  = 0;
    var_r1 = *arg1;
    if (var_r1 < 0) {
        var_r1 = 0 - var_r1;
    }
    *arg0 = var_r1;
}
