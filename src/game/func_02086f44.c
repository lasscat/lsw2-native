/* Converted from lsw2-cpp (func_02086f44) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

u32 func_02086f44(s32 arg0, u32 arg1) {
    u32 var_r5;

    var_r5 = arg1;
    do {
        var_r5 += 1;
        if (var_r5 >= 0x47U) {
            var_r5 = 0;
        }
    } while (game_save_is_character_unlocked(arg0, var_r5) == 0);
    return var_r5;
}
