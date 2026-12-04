/* Converted from lsw2-cpp (func_02053808) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_02053808(s32 arg0, ds_ptr arg1) {
    s32 temp_r4;
    s32 temp_r4_2;
    ds_ptr temp_r0;

    temp_r4 = DS_FIELD_R(s32, arg1, 0) >> 0xC;
    DS_FIELD_W(s16, func_020531d8((ds_ptr) arg0), 0x1E, (s16) temp_r4);
    temp_r4_2 = DS_FIELD_R(s32, arg1, 4) >> 0xC;
    DS_FIELD_W(s16, func_020531d8((ds_ptr) arg0), 0x20, (s16) temp_r4_2);
    temp_r0 = func_020531d8((ds_ptr) arg0);
    DS_FIELD_W(u32, temp_r0, 4, DS_FIELD_R(u32, temp_r0, 4) | 1u);
}
