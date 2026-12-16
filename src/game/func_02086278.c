/* Converted from lsw2-cpp (func_02086278) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void game_save_unlock_all_characters(s32 arg0) {
    s32 var_r4;
    ds_ptr var_r5;

    var_r5 = DS_ADDR(data_020eedac);
    var_r4 = 0;
    do {
        if (DS_FIELD_R(u8, var_r5, 0) != 6) {
            game_save_unlock_character(arg0, var_r4);
        }
        var_r4 += 1;
        var_r5 += 0x14;
    } while (var_r4 < 0x64);
}
