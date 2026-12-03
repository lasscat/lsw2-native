/* Converted from lsw2-cpp (func_02053fc0) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_02053fc0(ds_ptr arg0, s32 arg1) {
    if (arg1 < 0) {
        DS_FIELD_W(s16, arg0, 8, (s16) ((0 - arg1) | 0x8000));
    } else if (arg1 > 0) {
        DS_FIELD_W(s16, arg0, 8, (s16) (arg1 | 0x4000));
    } else {
        DS_FIELD_W(s16, arg0, 8, 0);
    }
    DS_FIELD_W(u8, arg0, 0x1C, (u8) (DS_FIELD_R(u8, arg0, 0x1C) | 2));
}
