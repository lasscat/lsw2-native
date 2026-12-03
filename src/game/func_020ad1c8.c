/* Converted from lsw2-cpp (func_020ad1c8) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

s32 func_020ad1c8(ds_ptr arg0) {
    s32 var_r0;
    s32 var_r2;

    var_r0 = 0;
    var_r2 = 0;
    do {
        if (DS_FIELD_R(u16, arg0, 0x66) & (1 << var_r2)) {
            var_r0 = var_r2;
        }
        var_r2 += 1;
    } while (var_r2 < 0x10);
    return var_r0;
}
