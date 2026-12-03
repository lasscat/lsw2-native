/* Converted from lsw2-cpp (func_020bb74c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_020bb74c(void) {
    s32 *var_r3;
    s32 var_r2;

    var_r3 = DS_ADDR(data_0210dd7c);
    var_r2 = 0xB;
    do {
        if (DS_FIELD_R(u8, var_r3, 1) == 4) {
            DS_FIELD_W(u8, var_r3, 1, 1U);
        }
        var_r3 = (s32 *) ((s8 *) var_r3 - 0x1C);
        var_r2 -= 1;
    } while (var_r2 >= 0);
}
