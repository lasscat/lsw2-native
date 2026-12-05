/* Converted from lsw2-cpp (func_02090858) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_02090858(s32 arg0, s32 arg1, ds_ptr arg2) {
    ds_ptr temp_r1;

    temp_r1                          = (ds_ptr)((u32)arg0 + ((u32)arg1 << 3));
    DS_FIELD_W(s32, temp_r1, 0x3E8, (s32) DS_FIELD_R(s32, arg2, 0));
    DS_FIELD_W(u8, temp_r1, 0x3EC, (u8) DS_FIELD_R(u8, arg2, 4));
    DS_FIELD_W(u8, temp_r1, 0x3ED, (u8) DS_FIELD_R(u8, arg2, 5));
    DS_FIELD_W(u8, temp_r1, 0x3EE, (u8) DS_FIELD_R(u8, arg2, 6));
    DS_FIELD_W(u8, temp_r1, 0x3EF, (u8) DS_FIELD_R(u8, arg2, 7));
}
