/* Converted from lsw2-cpp (func_020863a4) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_020863a4(s32 arg0) {
    u8 var_r5;

    var_r5 = 0;
    do {
        if (*((u8 *) (DS_ADDR(data_020f4910) + (var_r5 * 4))) == 0) {
            func_020865ac(arg0, var_r5);
        }
        var_r5 += 1;
    } while ((u32) var_r5 < 0xFAU);
}
