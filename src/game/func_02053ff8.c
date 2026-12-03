/* Converted from lsw2-cpp (func_02053ff8) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_02053ff8(ds_ptr arg0, s32 arg1, s32 arg2) {
    DS_FIELD_W(u16, arg0, 0xA, (u16) ((DS_FIELD_R(u16, arg0, 0xA) & 0xC0) | arg1 | (arg2 << 8)));
    DS_FIELD_W(u8, arg0, 0x1C, (u8) (DS_FIELD_R(u8, arg0, 0x1C) | 4));
}
