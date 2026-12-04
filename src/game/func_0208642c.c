/* Converted from lsw2-cpp (func_0208642c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_0208642c(s32 arg0) {
    u8 var_r2;
    ds_ptr temp_r1;

    var_r2 = 0;
    do {
        temp_r1                          = arg0 + (var_r2 * 2);
        DS_FIELD_W(s8, temp_r1, 0x4374, 0);
        var_r2 += 1;
        DS_FIELD_W(s8, temp_r1, 0x4375, 0);
    } while ((u32) var_r2 < 0x64U);
}
