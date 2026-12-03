/* Converted from lsw2-cpp (func_020b3770) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_020b3770(ds_ptr arg0, u8 arg1) {
    s32 var_r2;
    u8 temp_r3;

    if (DS_FIELD_R(s32, arg0, 8) != 0) {
        return;
    }
    temp_r3 = DS_FIELD_R(u8, arg0, 0x10);
    if (temp_r3 == arg1) {
        return;
    }
    if (DS_FIELD_R(u8, arg0, 1) == arg1) {
        DS_FIELD_W(s32, arg0, 0xC, 0);
        DS_FIELD_W(u8, arg0, 0x10, (u8) DS_FIELD_R(u8, arg0, 1));
        return;
    }
    if (temp_r3 == 0) {
        var_r2 = 0xA;
    } else {
        var_r2 = 0x64;
    }
    DS_FIELD_W(s32, arg0, 0xC, var_r2);
    DS_FIELD_W(u8, arg0, 0x10, arg1);
}
