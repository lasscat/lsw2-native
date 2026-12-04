/* Converted from lsw2-cpp (func_02059944) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_02059944(s32 arg0, ds_ptr arg1) {
    ds_ptr temp_r0;

    temp_r0 = (ds_ptr)func_02067080(arg0, DS_FIELD_R(u8, arg1, 0), DS_FIELD_R(u8, arg1, 1));
    if (temp_r0 == 0) {
        return;
    }
    if (((DS_FIELD_R(u16, temp_r0, 0xC) & 1) | 2) == 0) {
        return;
    }
    DS_FIELD_W(s16, temp_r0, 0x6B6, (s16) DS_FIELD_R(u8, arg1, 2));
    DS_FIELD_W(s16, temp_r0, 0x6B8, (s16) DS_FIELD_R(u8, arg1, 2));
}
