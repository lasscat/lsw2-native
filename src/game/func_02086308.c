/* Converted from lsw2-cpp (func_02086308) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void game_save_unlock_all_extras(s32 arg0) {
    s32 var_r4;

    var_r4 = 0;
    do {
        game_save_unlock_extra(arg0, var_r4);
        var_r4 += 1;
    } while (var_r4 < 0x1D);
}
