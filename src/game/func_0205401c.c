/* Converted from lsw2-cpp (func_0205401c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_0205401c(ds_ptr arg0, s32 arg1) {
    if (arg1 < 0) {
        DS_FIELD_W(s16, arg0, 0xC, (s16) (0 - arg1));
        DS_FIELD_W(u16, arg0, 0xA, (u16) ((DS_FIELD_R(u16, arg0, 0xA) & ~0xC0) | 0xC0));
    } else if (arg1 > 0) {
        DS_FIELD_W(s16, arg0, 0xC, (s16) arg1);
        DS_FIELD_W(u16, arg0, 0xA, (u16) ((DS_FIELD_R(u16, arg0, 0xA) & ~0xC0) | 0x80));
    } else {
        DS_FIELD_W(s16, arg0, 0xC, 0);
        DS_FIELD_W(u16, arg0, 0xA, (u16) (DS_FIELD_R(u16, arg0, 0xA) & ~0xC0));
    }
    DS_FIELD_W(u8, arg0, 0x1C, (u8) (DS_FIELD_R(u8, arg0, 0x1C) | 4));
}
