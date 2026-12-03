/* Converted from lsw2-cpp (func_0202c710) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

ds_ptr func_0202c710(s32 arg0, s32 arg1, ds_ptr arg2, s32 arg3) {
    s32 var_ip;
    void *temp_r0;
    ds_ptr var_r2;
    void *var_r3;

    var_r2 = arg2;
    var_ip = 0;
    if (var_r2 == NULL) {
        return var_r2;
    }
    if ((DS_FIELD_R(s32, var_r2, 0x10) == 0) && (DS_FIELD_R(s32, var_r2, 8) == 0)) {
        temp_r0 = func_0202c7a4(arg0, arg1);
        var_r2  = temp_r0;
        var_ip  = 1;
        if (var_r2 == NULL) {
            return temp_r0;
        }
        goto block_8;
    }
block_8:
    if (var_ip != 0) {
        var_r3 = DS_FIELD_R(ds_ptr, var_r2, 0x10);
    } else {
        var_r3 = DS_FIELD_R(ds_ptr, var_r2, 8);
        if (var_r3 != NULL) {
            var_r3 -= 4;
        }
        if (var_r3 == NULL) {
            var_r3 = DS_FIELD_R(ds_ptr, var_r2, 0x10);
        }
    }
    if ((arg3 != 0) && (DS_FIELD_R(s32, DS_FIELD_R(ds_ptr, var_r3, 4), 8) != arg3)) {
        return func_0202c710(arg0, arg1, var_r3, arg3);
    }
    return var_r3;
}
