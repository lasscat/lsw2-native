/* Converted from lsw2-cpp (func_020675d8) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_020675d8(ds_ptr arg0, s32 arg1) {
    u32 temp_r4;

    if (arg1 == 0) {
        return;
    }
    temp_r4 = arg1 - 1;
    if ((temp_r4 == 0) && (DS_FIELD_R(u8, arg0, 0x23) == 1)) {
        return;
    }
    if (temp_r4 >= (u32) DS_FIELD_R(u16, arg0, 0x1A)) {
        return;
    }
    func_02067a98(DS_FIELD_R(s32, arg0, 8) + (temp_r4 * 8), DS_FIELD_R(s32, arg0, 0));
    if (temp_r4 == 0) {
        DS_FIELD_W(u8, arg0, 0x23, 1U);
    }
}
