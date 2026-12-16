/* Converted from lsw2-cpp (func_020870d0) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

s32 func_020870d0(s32 arg0) {
    s32 var_r6;
    u32 var_r7;

    var_r7 = 0;
loop_1:
    if (var_r7 > 0x1EU) {
        var_r6 = 0x38;
    } else {
        var_r6 = func_02062a7c(0, 0x47);
        var_r7 = (u32) (u8) (var_r7 + 1);
        if (game_save_is_character_unlocked(arg0, var_r6) == 0) {
            goto loop_1;
        }
    }
    return var_r6;
}
