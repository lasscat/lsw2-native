/* Converted from lsw2-cpp (func_020867ec) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

s32 game_save_is_extra_enabled(s32 arg0, s32 arg1) {
    s32 var_r0;

    var_r0 = 1;
    if (!(DS_FIELD_R(s32, (arg0 + ((arg1 >> 5) * 4)), 0x4518) & (1 << (arg1 & 0x1F)))) {
        var_r0 = 0;
    }
    return var_r0;
}
