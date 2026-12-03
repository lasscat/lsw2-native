/* Converted from lsw2-cpp (func_02096748) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_02096748(ds_ptr arg0, s32 arg1, s32 arg2) {
    void *temp_ip;
    void *var_lr;

    var_lr = DS_FIELD_R(ds_ptr, arg0, 4);
    if (var_lr == NULL) {
        return;
    }
loop_2:
    temp_ip = DS_FIELD_R(ds_ptr, var_lr, 0);
    if ((DS_FIELD_R(u8, temp_ip, 0x21) == arg2) && (DS_FIELD_R(u8, temp_ip, 0x20) == arg1)) {
        func_0209678c(arg0, temp_ip);
        return;
    }
    var_lr = DS_FIELD_R(ds_ptr, var_lr, 4);
    if (var_lr == NULL) {
        return;
    }
    goto loop_2;
}
