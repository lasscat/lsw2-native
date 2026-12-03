/* Converted from lsw2-cpp (func_020111b0) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

s32 func_020111b0(ds_ptr arg0, s32 arg1) {
    s32 var_r0;

    var_r0 = DS_FIELD_R(s32, arg0, 0x1B8) & arg1;
    if (var_r0 & 0x40) {
        var_r0 = 0;
    }
    return var_r0;
}
