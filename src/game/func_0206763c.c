/* Converted from lsw2-cpp (func_0206763c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_0206763c(ds_ptr arg0, s32 arg1) {
    u32 temp_r4;

    if (arg1 == 0) {
        return;
    }
    temp_r4 = arg1 - 1;
    if (temp_r4 == 0) {
        if (DS_FIELD_R(u8, arg0, 0x24) == 1) {
            return;
        }
        DS_FIELD_W(u8, arg0, 0x24, 1U);
        goto block_6;
    }
block_6:
    if (temp_r4 >= (u32) DS_FIELD_R(u16, arg0, 0x18)) {
        return;
    }
    func_02067800(DS_FIELD_R(s32, arg0, 4) + (temp_r4 * 8));
    if (DS_FIELD_R(u8, arg0, 0x23) != 1) {
        return;
    }
    func_020679f0(DS_FIELD_R(s32, arg0, 4) + (temp_r4 * 8));
}
