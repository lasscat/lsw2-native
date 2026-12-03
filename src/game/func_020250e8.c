/* Converted from lsw2-cpp (func_020250e8) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_020250e8(ds_ptr arg0) {
    s8 temp_r3;

    temp_r3 = DS_FIELD_R(s8, arg0, 0x1D8);
    if ((s32) temp_r3 > (s32) DS_FIELD_R(u8, arg0, 0x1DC)) {
        return;
    }
    DS_FIELD_W(s8, arg0, 0x1D8, (s8) (temp_r3 + 1));
    if ((s32) DS_FIELD_R(s8, arg0, 0x1D8) >= (s32) DS_FIELD_R(u8, arg0, 0x1DC)) {
        DS_FIELD_W(s8, arg0, 0x232, 1);
    }
}
