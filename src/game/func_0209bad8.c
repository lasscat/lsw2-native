/* Converted from lsw2-cpp (func_0209bad8) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

u8 func_0209bad8(s32 arg0) {
    s32 temp_r4;
    u8 var_r5;
    u8 var_r6;

    var_r5 = 0;
    var_r6 = 1;
    if (func_02073034() > 1) {
        do {
            temp_r4 = func_0209bc04(arg0, var_r6);
            if (temp_r4 > func_0209bc04(arg0, var_r5)) {
                var_r5 = var_r6;
            }
            var_r6 += 1;
        } while ((s32) var_r6 < func_02073034());
    }
    return var_r5;
}
