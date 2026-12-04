/* Converted from lsw2-cpp (func_0201edec) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_0201edec(ds_ptr arg0) {
    u16 temp_r2;

    temp_r2 = DS_FIELD_R(u16, arg0, 0x212);
    if ((temp_r2 == 0x112) || (temp_r2 == 0x40)) {
        if (DS_FIELD_R(u8, arg0, 0x1BC) != 0) {
            return;
        }
        DS_FIELD_W(u8, arg0, 0x1BC, 1U);
        DS_VCALL(arg0, 0x24, s32(*)(ds_ptr, s32, s32, s32, s32), arg0, 0x56, 0, 1, 0);
    } else {
        func_020166c8(arg0);
    }
}
