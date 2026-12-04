/* Converted from lsw2-cpp (func_0205e464) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_0205e464(void) {
    s32 temp_r5;
    s32 var_r6;
    u32 var_r7;
    s32 var_r1;
    s32 temp_r4;

    var_r6  = (func_020cdf5c(0) + 3) & ~3;
    temp_r5 = func_020cdf48(0);
    var_r1  = var_r6;
    var_r7  = 0;
    do {
        var_r6 += DS_FIELD_R(u32, DS_ADDR(data_020edc3c), (u32)var_r7 << 2) & ~3;
        func_0205e778(var_r7, var_r1, var_r6);
        var_r7 += 1;
        var_r1 = var_r6;
    } while (var_r7 < 3U);
    func_0205e778(3U, var_r1, (temp_r5 & ~3) - 4);
    temp_r4 = func_020cdf5c(4);
    func_0205e778(4U, (temp_r4 + 3) & ~3, func_020cdf48(4) & ~3);
}
