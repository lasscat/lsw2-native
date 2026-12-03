/* Converted from lsw2-cpp (func_020aaa8c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_020aaa8c(s32 arg0) {
    void *temp_r1;
    void *var_r4;

    var_r4 = DS_FIELD_R(ds_ptr, arg0, 0x398);
    if (var_r4 == NULL) {
        return;
    }
    do {
        temp_r1 = DS_FIELD_R(ds_ptr, var_r4, 0);
        if ((temp_r1 != NULL) && ((u32) (DS_FIELD_R(s32, temp_r1, 0x24) - 2) <= 1U)) {
            func_020aa7c0(arg0, (s32) temp_r1);
        }
        var_r4 = DS_FIELD_R(ds_ptr, var_r4, 4);
    } while (var_r4 != NULL);
}
