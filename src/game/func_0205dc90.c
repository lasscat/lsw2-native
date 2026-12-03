/* Converted from lsw2-cpp (func_0205dc90) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

s32 func_0205dc90(ds_ptr arg0, ds_ptr arg1, s32 arg2) {
    s32 var_r0;
    ds_ptr var_r1;

    var_r1 = arg1;
    if (var_r1 == NULL) {
        return 0;
    }
    if (var_r1 != NULL) {
        var_r1 -= 4;
    }
    var_r0 = DS_FIELD_R(s32, var_r1, 0x10);
    if (var_r0 == 0) {
        var_r0 = DS_FIELD_R(s32, func_0205dcf8(arg0, var_r1, 2), 0xC);
        if (var_r0 != 0) {
            var_r0 -= 4;
        }
    }
    if ((arg2 != 0) && (var_r0 == 0)) {
        var_r0 = DS_FIELD_R(s32, arg0, 8);
        if (var_r0 != 0) {
            var_r0 -= 4;
        }
    }
    if (var_r0 != 0) {
        var_r0 += 4;
    }
    return var_r0;
}
