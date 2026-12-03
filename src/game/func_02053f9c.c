/* Converted from lsw2-cpp (func_02053f9c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_02053f9c(ds_ptr arg0, s32 arg1) {
    s32 temp_r1;
    s32 var_r1;

    temp_r1 = DS_FIELD_R(s32, arg0, 4);
    if (arg1 != 0) {
        var_r1 = temp_r1 | 0x40000000;
    } else {
        var_r1 = temp_r1 & ~0x40000000;
    }
    DS_FIELD_W(s32, arg0, 4, var_r1);
    DS_FIELD_W(u8, arg0, 0x1C, (u8) (DS_FIELD_R(u8, arg0, 0x1C) | 1));
}
