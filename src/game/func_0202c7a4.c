/* Converted from lsw2-cpp (func_0202c7a4) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

s32 func_0202c7a4(s32 arg0, s32 arg1, s32 arg2) {
    void *var_r2;
    void *var_r3;

    if (arg2 == arg1) {
        return 0;
    }
    var_r2 = DS_FIELD_R(ds_ptr, arg2, 0xC);
    if (var_r2 != NULL) {
        var_r2 -= 4;
    }
    if (var_r2 == NULL) {
        return 0;
    }
    if (DS_FIELD_R(s32, var_r2, 0x10) != 0) {
        return (s32) var_r2;
    }
    var_r3 = DS_FIELD_R(ds_ptr, var_r2, 0x14);
    if (var_r3 != NULL) {
        do {
            var_r2 = var_r3;
            var_r3 = DS_FIELD_R(ds_ptr, var_r3, 0x14);
        } while (var_r3 != NULL);
    }
    return func_0202c7a4(arg0, arg1, (s32) var_r2);
}
