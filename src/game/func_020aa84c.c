/* Converted from lsw2-cpp (func_020aa84c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_020aa84c(ds_ptr arg0, s32 arg1) {
    s32 *temp_r3;
    void *var_ip;

    var_ip = DS_FIELD_R(ds_ptr, arg0, 0x398);
    if (var_ip == NULL) {
        return;
    }
loop_2:
    temp_r3 = DS_FIELD_R(ds_ptr, var_ip, 0);
    if ((temp_r3 != NULL) && (*temp_r3 == arg1)) {
        func_020aa7c0(arg0, temp_r3);
        return;
    }
    var_ip = DS_FIELD_R(ds_ptr, var_ip, 4);
    if (var_ip == NULL) {
        return;
    }
    goto loop_2;
}
