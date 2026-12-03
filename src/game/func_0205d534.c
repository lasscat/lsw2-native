/* Converted from lsw2-cpp (func_0205d534) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

s32 func_0205d534(ds_ptr arg0, ds_ptr arg1, s32 arg2) {
    s32 var_r1;

    var_r1 = DS_FIELD_R(s32, arg1, 8);
    if ((arg2 != 0) && (var_r1 == 0)) {
        var_r1 = DS_FIELD_R(s32, arg0, 8);
    }
    return var_r1;
}
