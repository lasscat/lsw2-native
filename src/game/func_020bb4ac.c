/* Converted from lsw2-cpp (func_020bb4ac) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_020bb4ac(s8 arg0) {
    s32 var_r1;
    ds_ptr var_r2;

    var_r2                                = DS_ADDR(data_0210dd82);
    DS_FIELD_W(s8, DS_ADDR(data_0210db84), 0xC1, arg0);
    var_r1                                = 0xB;
    do {
        var_r1 -= 1;
        DS_FIELD_W(u8, var_r2, 0, (DS_FIELD_R(u8, var_r2, 0) & ~1) | 1);
        var_r2 -= 0x1C;
    } while (var_r1 >= 0);
}
