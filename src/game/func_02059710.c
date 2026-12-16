/* Converted from lsw2-cpp (func_02059710) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_02059710(s32 arg0, ds_ptr arg1) {
    game_dialog_open(DS_ADDR(data_02102900), 0, DS_FIELD_R(u8, arg1, 0) + 0x2AE, -1, 2, 0);
    func_02060204(DS_ADDR(data_02102900), 0, DS_FIELD_R(u8, arg1, 1), DS_FIELD_R(u8, arg1, 2));
}
