/* Converted from lsw2-cpp (func_020bb180) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_020bb180(void) {
    if (DS_FIELD_R(s32, DS_ADDR(data_0210db84), 0x9C) & 4) {
        return;
    }
    func_020b9d94();
    SND_WaitForFreeCommand(1);
    SND_StopTimer(DS_FIELD_R(u16, DS_ADDR(data_0210e184), 0x64), DS_FIELD_R(u8, DS_ADDR(data_0210db84), 0x666),
                  DS_FIELD_R(u8, DS_ADDR(data_0210db84), 0x667), 0);
    DS_FIELD_W(s32, DS_ADDR(data_0210db84), 0x9C, (s32) (DS_FIELD_R(s32, DS_ADDR(data_0210db84), 0x9C) | 4));
}
