/* Converted from lsw2-cpp (func_02055978) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_02055978(ds_ptr arg0) {
    s16 temp_r1;
    u16 temp_r1_2;

    if (DS_FIELD_R(u8, arg0, 0) == 0) {
        return;
    }
    temp_r1                   = DS_FIELD_R(s16, arg0, 4);
    DS_FIELD_W(s16, arg0, 4, (s16) (temp_r1 - 1));
    if (temp_r1 != 0) {
        return;
    }
    DS_FIELD_W(s16, arg0, 4, (s16) DS_FIELD_R(u16, arg0, 6));
    temp_r1_2                 = DS_FIELD_R(u16, arg0, 8);
    if (DS_FIELD_R(u16, arg0, 0x12) == temp_r1_2) {
        DS_FIELD_W(u16, arg0, 0x12, (u16) DS_FIELD_R(u16, arg0, 0xA));
    } else {
        DS_FIELD_W(u16, arg0, 0x12, temp_r1_2);
    }
    func_02055b24(DS_FIELD_R(u16, arg0, 2), DS_FIELD_R(u16, arg0, 0x12) * 2, DS_FIELD_R(u16, arg0, 0xE),
                  DS_FIELD_R(u16, arg0, 0xC), DS_FIELD_R(s32, arg0, 0x14));
}
