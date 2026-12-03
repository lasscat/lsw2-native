/* Converted from lsw2-cpp (func_0209ce58) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_0209ce58(s32 arg0) {
    u8 var_r5;

    var_r5 = 0;
    do {
        if (DS_FIELD_R(s32, ((s32 *) (DS_ADDR(data_0210930c) + (var_r5 * 4))), 0x4C) != 0) {
            func_0209ce9c(arg0, var_r5);
        }
        var_r5 += 1;
    } while ((u32) var_r5 < 4U);
}
