/* Converted from lsw2-cpp (func_020bb6b0) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_020bb6b0(u32 arg0, s32 arg1) {
    s32 temp_r4;

    if (arg0 == 0xFFFFFFFFU) {
        return;
    }
    temp_r4 = ((arg0 & 0xFF) * 0x1C) + DS_ADDR(data_0210dc48);

    if (func_020bb918(arg0) != 0) {
        if (DS_FIELD_R(u8, temp_r4, 1) == 3) {
            SND_WaitForFreeCommand(1);
            SND_StopTimer(1 << DS_FIELD_R(u8, temp_r4, 2), 0, 0, 0);
            DS_FIELD_W(s32, temp_r4, 0x18, SND_GetCurrentCommandTag());
            func_020bb488(DS_FIELD_R(u8, temp_r4, 2), (arg0 & 0xFF) | 0x20);
        }
        DS_FIELD_W(u8, temp_r4, 1, (u8) (arg1 + 1));
        return;
    }
    if ((arg1 == 1) && (DS_FIELD_R(u8, temp_r4, 1) == 0)) {
        DS_FIELD_W(u8, temp_r4, 1, 1U);
    }
}
