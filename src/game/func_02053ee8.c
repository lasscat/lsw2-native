/* Converted from lsw2-cpp (func_02053ee8) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_02053ee8(ds_ptr arg0, s32 arg1, s32 arg2) {
    DS_FIELD_W(s32, arg0, 4, (s32) ((DS_FIELD_R(s32, arg0, 4) & 0xFFF0E0F0) | 0x10000 | arg1));
    if (arg2 != 0) {
        DS_FIELD_W(s32, arg0, 4, (s32) (DS_FIELD_R(s32, arg0, 4) | 0x108));
    }
    DS_FIELD_W(u8, arg0, 0x1C, (u8) (DS_FIELD_R(u8, arg0, 0x1C) | 1));
}
