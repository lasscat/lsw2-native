/* Converted from lsw2-cpp (func_0209f55c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_0209f55c(ds_ptr arg0, s32 arg1, s16 arg2) {
    DS_FIELD_W(s16, arg0, 0xAC, arg2);
    DS_FIELD_W(s16, arg0, 0xAE, 0xF5);
    DS_FIELD_W(s8, arg0, 0xB1, 0);
    func_020acbc4(arg0, arg1);
    DS_FIELD_W(u16, arg0, 0xB2, (u16) ((DS_FIELD_R(u16, arg0, 0xB2) & ~1) | 1));
}
