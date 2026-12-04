/* Converted from lsw2-cpp (func_02053aac) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_02053aac(ds_ptr arg0, s32 arg1) {
    ds_ptr temp_r0;

    temp_r0                   = func_020531d8(arg1);
    DS_FIELD_W(s32, arg0, 0, 0);
    DS_FIELD_W(s32, arg0, 4, 0);
    DS_FIELD_W(s32, arg0, 0, (s32) DS_FIELD_R(s32, temp_r0, 8));
    DS_FIELD_W(s32, arg0, 4, (s32) DS_FIELD_R(s32, temp_r0, 0xC));
}
