/* Converted from lsw2-cpp (func_0208b3f0) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_0208b3f0(ds_ptr arg0, s32 arg1) {
    if (DS_FIELD_R(s32, arg0, 0x78) & 0x14) {
        return;
    }
    func_020601d8(DS_ADDR(data_02102900), arg0 + 8, 0x12A, 5, 1);
    game_dialog_open(DS_ADDR(data_02102900), 0, arg1, -1, 0, 1);
}
