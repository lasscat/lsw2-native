/* Converted from lsw2-cpp (func_020b3b38) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_020b3b38(ds_ptr arg0, u8 arg1, s8 arg2) {
    u8 temp_r3;

    temp_r3 = DS_FIELD_R(u8, arg0, 1);
    if (temp_r3 == 1) {
        if (DS_FIELD_R(u8, arg0, 0x3A) == arg1) {
            DS_FIELD_W(s8, arg0, 0x39, 1);
        } else {
            DS_FIELD_W(s8, arg0, 0x39, 2);
            DS_FIELD_W(u8, arg0, 0x3B, arg1);
            DS_FIELD_W(s8, arg0, 0x3D, arg2);
        }
    } else if (temp_r3 == 2) {
        if (DS_FIELD_R(u8, arg0, 0x3B) == arg1) {
            DS_FIELD_W(s8, arg0, 0x39, 2);
        } else {
            DS_FIELD_W(s8, arg0, 0x39, 1);
            DS_FIELD_W(u8, arg0, 0x3A, arg1);
            DS_FIELD_W(s8, arg0, 0x3C, arg2);
        }
    } else {
        DS_FIELD_W(s8, arg0, 0x39, 1);
        DS_FIELD_W(u8, arg0, 0x3A, arg1);
        DS_FIELD_W(s8, arg0, 0x3C, arg2);
    }
    DS_FIELD_W(s8, arg0, 0x38, 2);
}
