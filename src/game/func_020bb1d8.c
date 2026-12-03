/* Converted from lsw2-cpp (func_020bb1d8) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_020bb1d8(void) {
    if (!(DS_FIELD_R(s32, DS_ADDR(data_0210db84), 0x9C) & 4)) {
        return;
    }
    DS_FIELD_W(s32, DS_ADDR(data_0210db84), 0x9C, (s32) (DS_FIELD_R(s32, DS_ADDR(data_0210db84), 0x9C) & ~4));
    if (DS_FIELD_R(u8, DS_ADDR(data_0210db84), 0x5D8) != 7) {
        DS_FIELD_W(s32, DS_ADDR(data_0210db84), 0x608, 0);
        func_0205e624(DS_ADDR(data_0210e194), 0, 0x20);
        DS_FIELD_W(s32, DS_ADDR(data_0210db84), 0x638, 0);
        func_0205e624(DS_ADDR(data_0210e1c4), 0, 0x20);
    }
    SND_WaitForFreeCommand(5);
    func_020b9de4();
    SND_StartTimer(DS_FIELD_R(u16, DS_ADDR(data_0210e184), 0x64), DS_FIELD_R(u8, DS_ADDR(data_0210db84), 0x666),
                   DS_FIELD_R(u8, DS_ADDR(data_0210db84), 0x667), 0);
}
