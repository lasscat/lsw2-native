/* Converted from lsw2-cpp (func_0201e6a4) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_0201e6a4(ds_ptr arg0, ds_ptr arg1, s32 arg2, s32 arg3) {
    u16 temp_r1;

    if (DS_FIELD_R(u8, DS_ADDR(data_020f0214), (u32)arg3 * 2) == 0) {
        return;
    }
    temp_r1 = DS_FIELD_R(u16, arg1, 0xC);
    if ((temp_r1 != 0x10) && (temp_r1 != 0x8000)) {
        return;
    }
    if ((u32) DS_FIELD_R(u8, arg0, 0x1BC) <= 2U) {
        DS_FIELD_W(u8, arg0, 0x1BC, 3U);
    }
}
