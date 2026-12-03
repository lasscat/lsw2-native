/* Converted from lsw2-cpp (func_02010338) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_02010338(ds_ptr arg0, s32 arg1) {
    ds_ptr temp_r3;

    temp_r3 = DS_FIELD_R(ds_ptr, arg0, 0xDC);
    if (arg1 != 0) {
        func_020c61e0(temp_r3 + DS_FIELD_R(s32, (temp_r3 + DS_FIELD_R(u16, temp_r3, 0xE)), 0xC), 0, 0x400);
        return;
    }
    func_020c61e0(temp_r3 + DS_FIELD_R(s32, (temp_r3 + DS_FIELD_R(u16, temp_r3, 0xE)), 0xC), 1, 0x400);
}
