/* Converted from lsw2-cpp (func_020aa890) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_020aa890(ds_ptr arg0, ds_ptr arg1) {
    ds_ptr temp_ip;
    ds_ptr var_lr;

    var_lr = DS_FIELD_R(ds_ptr, arg0, 0x398);
    if (var_lr == 0) {
        return;
    }
loop_2:
    temp_ip = DS_FIELD_R(ds_ptr, var_lr, 0);
    if (temp_ip != 0) {
        if ((DS_FIELD_R(s32, arg1, 0) == DS_FIELD_R(s32, temp_ip, 4)) &&
            (DS_FIELD_R(s32, arg1, 4) == DS_FIELD_R(s32, temp_ip, 8)) &&
            (DS_FIELD_R(s32, arg1, 8) == DS_FIELD_R(s32, temp_ip, 0xC))) {
            func_020aa7c0(arg0, temp_ip);
            return;
        }
        goto block_9;
    }
block_9:
    var_lr = DS_FIELD_R(ds_ptr, var_lr, 4);
    if (var_lr == 0) {
        return;
    }
    goto loop_2;
}
