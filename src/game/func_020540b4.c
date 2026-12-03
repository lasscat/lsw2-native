/* Converted from lsw2-cpp (func_020540b4) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_020540b4(ds_ptr arg0, s16 arg1, s16 arg2) {
    DS_FIELD_W(s16, arg0, 0x18, arg1);
    DS_FIELD_W(s16, arg0, 0x1A, arg2);
    DS_FIELD_W(u8, arg0, 0x1C, (u8) (DS_FIELD_R(u8, arg0, 0x1C) | 8));
}
