/* Converted from lsw2-cpp (func_0206556c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_0206556c(s32 arg0, s32 arg1) {
    s32 temp_r4;
    u16 temp_r0;

    temp_r4 = (arg1 * 0x1C) + ((arg0 * 0x38) + DS_ADDR(data_021047fc));
    temp_r0 = DS_FIELD_R(u16, temp_r4, 2);
    if (temp_r0 == 0) {
        return;
    }
    DS_FIELD_W(u16, temp_r4, 2, (u16) (temp_r0 - 1));
    func_0205ab6c(DS_FIELD_R(u16, temp_r4, 0));
    if (DS_FIELD_R(u16, temp_r4, 2) != 0) {
        return;
    }
    DS_FIELD_W(s16, temp_r4, 0xA, 0);
    DS_FIELD_W(s16, temp_r4, 0xC, 0);
    DS_FIELD_W(s8, temp_r4, 8, 0);
    DS_FIELD_W(s8, temp_r4, 0xE, 0);
    DS_FIELD_W(s32, temp_r4, 0x10, 0);
    DS_FIELD_W(s32, temp_r4, 0x14, 0);
    DS_FIELD_W(s32, temp_r4, 0x18, 0);
    DS_FIELD_W(s32, temp_r4, 4, 0);
}
