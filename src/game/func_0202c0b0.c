/* Converted from lsw2-cpp (func_0202c0b0) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

s32 func_0202c0b0(ds_ptr arg0) {
    void *var_r0;

    var_r0 = DS_FIELD_R(ds_ptr, arg0, 8);
    if (var_r0 != NULL) {
        var_r0 -= 4;
    }
    if (var_r0 != NULL) {
        return DS_FIELD_R(s32, var_r0, 4);
    }
    return 0;
}
