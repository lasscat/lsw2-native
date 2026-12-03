/* Converted from lsw2-cpp (func_020373c4) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_020373c4(ds_ptr arg0) {
    u16 temp_r1;

    temp_r1 = DS_FIELD_R(u16, arg0, 0xE);
    if (temp_r1 == 0) {
        return;
    }
    DS_FIELD_W(u16, arg0, 0xE, (u16) (temp_r1 - 1));
    if ((u32) temp_r1 > 1U) {
        return;
    }
    func_0202c374(DS_FIELD_R(s32, arg0, 4) + 0x5E0, arg0);
    DS_FIELD_W(u8, arg0, 0xC, (u8) (DS_FIELD_R(u8, arg0, 0xC) | 1));
}
