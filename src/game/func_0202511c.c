/* Converted from lsw2-cpp (func_0202511c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_0202511c(ds_ptr arg0) {
    if ((DS_FIELD_R(u16, arg0, 0x212) == 0x2B) && ((s32) DS_FIELD_R(s8, arg0, 0x1D8) < (s32) DS_FIELD_R(u8, arg0, 0x1DC))) {
        DS_FIELD_W(s8, arg0, 0x232, 0);
    }
    func_020166c8(arg0);
}
