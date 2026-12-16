/* Converted from lsw2-cpp (func_02086204) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

s32 game_save_has_flag(s32 arg0, s32 arg1) {
    s32 var_r2;

    var_r2 = 1;
    if (!(DS_FIELD_R(s32, (arg0 + ((arg1 >> 5) * 4)), 0x4488) & (1 << (arg1 & 0x1F)))) {
        var_r2 = 0;
    }
    if (var_r2 == 1) {
        return 1;
    }
    return 0;
}
