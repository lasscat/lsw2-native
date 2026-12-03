/* Converted from lsw2-cpp (func_020ad2a8) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

s32 func_020ad2a8(ds_ptr arg0, ds_ptr arg1) {
    s32 var_r4;

    var_r4 = 0;
    if (func_02073034() > 0) {
    loop_1:
        if (DS_FIELD_R(s32, arg1, 4) != DS_FIELD_R(s32, arg0, 4)) {
            return 0;
        }
        var_r4 += 1;
        if (var_r4 >= func_02073034()) {
            goto block_4;
        }
        goto loop_1;
    }
block_4:
    if (DS_FIELD_R(u16, arg1, 0) == DS_FIELD_R(u16, arg0, 0)) {
        return 1;
    }
    return 0;
}
