/* Converted from lsw2-cpp (func_020b9d94) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_020b9d94(void) {
    if (DS_FIELD_R(s32, DS_ADDR(data_0210dc20), 0x498) == 0) {
        return;
    }
    if (DS_FIELD_R(s32, DS_ADDR(data_0210dc20), 0x498) & 0x20) {
        return;
    }
    SND_WaitForFreeCommand(1);
    SND_StopTimer(0xA, 3, 1, 0);
    DS_FIELD_W(s32, DS_ADDR(data_0210dc20), 0x498, (s32) (DS_FIELD_R(s32, DS_ADDR(data_0210dc20), 0x498) | 0x20));
}
