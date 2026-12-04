/* Converted from lsw2-cpp (func_0201e67c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_0201e67c(ds_ptr arg0, ds_ptr arg1) {
    u16 temp_r1;

    temp_r1 = DS_FIELD_R(u16, DS_FIELD_R(ds_ptr, arg1, 0), 0xC);
    if ((temp_r1 != 1) && (temp_r1 != 0x10)) {
        return;
    }
    if ((u32) DS_FIELD_R(u8, arg0, 0x1BC) <= 2U) {
        DS_FIELD_W(u8, arg0, 0x1BC, 3U);
    }
}
