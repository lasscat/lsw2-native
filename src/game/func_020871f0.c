/* Converted from lsw2-cpp (func_020871f0) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_020871f0(s32 arg0) {
    u8 var_r5;

    var_r5 = 0;
    do {
        if ((func_02086740(arg0, var_r5) == 0) && (game_save_is_extra_enabled(arg0, var_r5) != 0)) {
            func_02086810(arg0, var_r5, 0);
        }
        var_r5 += 1;
    } while ((u32) var_r5 < 0x1DU);
}
