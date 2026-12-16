/* Converted from lsw2-cpp (func_020862b8) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void game_save_unlock_all_parts(s32 arg0) {
    s32 var_r4;

    var_r4 = 0;
    do {
        func_020865ac(arg0, var_r4);
        var_r4 += 1;
    } while (var_r4 < 0xFA);
}
