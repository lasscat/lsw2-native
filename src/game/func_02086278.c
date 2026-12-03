/* Converted from lsw2-cpp (func_02086278) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_02086278(s32 arg0) {
    s32 var_r4;
    u8 *var_r5;

    var_r5 = DS_ADDR(data_020eedac);
    var_r4 = 0;
    do {
        if (*var_r5 != 6) {
            func_02086458(arg0, var_r4);
        }
        var_r4 += 1;
        var_r5 += 0x14;
    } while (var_r4 < 0x64);
}
