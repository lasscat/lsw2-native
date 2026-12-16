/* Converted from lsw2-cpp (func_0205cf50) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void game_input_clear_all_records(s32 arg0) {
    s32 var_r4;
    s32 var_r5;

    var_r5 = arg0;
    var_r4 = 0;
    do {
        func_02059e4c(var_r5);
        var_r4 += 1;
        var_r5 += 0xA;
    } while (var_r4 < 4);
}
