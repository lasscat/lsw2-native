/* Converted from lsw2-cpp (func_020a6efc) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

u8 func_020a6efc(ds_ptr arg0, s32 arg1, s32 arg2) {
    u8 var_r4;

    var_r4 = arg2 + 1;
    if ((u32) var_r4 >= func_02067b54(DS_FIELD_R(s32, arg0, 0x21C))) {
        if (DS_FIELD_R(u8, arg0, 0x241) != 0) {
            var_r4 = 0;
        } else {
            var_r4 = arg1 - 1;
        }
    }
    return var_r4;
}
