/* Converted from lsw2-cpp (func_0207c018) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_0207c018(ds_ptr arg0, s32 arg1, s32 arg2) {
    u8 temp_r1;

    if (arg1 == 1) {
        return;
    }
    if (arg2 == 1) {
        temp_r1 = DS_FIELD_R(u8, arg0, 0xDE);
        if (temp_r1 == 0) {
            DS_FIELD_W(s8, arg0, 0xDF, 0);
        } else if (temp_r1 == 1) {
            DS_FIELD_W(s8, arg0, 0xDF, 1);
        }
    }
    DS_FIELD_W(u8, arg0, 0xDE, 2U);
}
