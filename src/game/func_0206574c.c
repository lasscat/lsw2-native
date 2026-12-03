/* Converted from lsw2-cpp (func_0206574c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_0206574c(ds_ptr arg0, s32 arg1, s32 arg2) {
    if (arg1 != -2) {
        if (DS_FIELD_R(s32, arg0, 0x2C) == 1) {
            DS_FIELD_W(s32, arg0, 0xC, arg1);
            DS_FIELD_W(s32, arg0, 0x14, 0);
        } else {
            DS_FIELD_W(s32, arg0, 0xC, (s32) (arg1 & 0xF));
            DS_FIELD_W(s32, arg0, 0x14, (s32) ((arg1 >> 4) << 0xC));
        }
    }
    if (arg2 != -2) {
        DS_FIELD_W(s32, arg0, 0x10, arg2);
    }
}
