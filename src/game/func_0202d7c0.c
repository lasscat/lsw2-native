/* Converted from lsw2-cpp (func_0202d7c0) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

s32 func_0202d7c0(ds_ptr arg0, ds_ptr arg1_va, ds_ptr arg2_va) {
    u32 *arg1 = (arg1_va != 0u) ? DS_PTR(u32, arg1_va) : NULL;
    u32 *arg2 = (arg2_va != 0u) ? DS_PTR(u32, arg2_va) : NULL;
    s32 var_lr;
    u8 temp_ip;
    u8 temp_r1;

    temp_ip = DS_FIELD_R(u8, arg0, 3);
    var_lr  = 0;
    if ((u32) temp_ip < (u32) *arg1) {
        *arg1  = (u32) temp_ip;
        var_lr = 1;
    }
    temp_r1 = DS_FIELD_R(u8, arg0, 2);
    if ((u32) temp_r1 > (u32) *arg2) {
        var_lr = 1;
        *arg2  = (u32) temp_r1;
    }
    return var_lr;
}
