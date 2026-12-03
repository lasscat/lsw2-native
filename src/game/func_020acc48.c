/* Converted from lsw2-cpp (func_020acc48) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_020acc48(ds_ptr arg0, ds_ptr arg1, ds_ptr arg2, ds_ptr arg3) {
    DS_FIELD_W(s32, arg0, 0x24, (s32) DS_FIELD_R(s32, arg1, 0));
    DS_FIELD_W(s32, arg0, 0x28, (s32) DS_FIELD_R(s32, arg1, 4));
    DS_FIELD_W(s32, arg0, 0x2C, (s32) DS_FIELD_R(s32, arg1, 8));
    DS_FIELD_W(s32, arg0, 0x30, (s32) DS_FIELD_R(s32, arg3, 0));
    DS_FIELD_W(s32, arg0, 0x34, (s32) DS_FIELD_R(s32, arg3, 4));
    DS_FIELD_W(s32, arg0, 0x38, (s32) DS_FIELD_R(s32, arg3, 8));
    DS_FIELD_W(u16, arg0, 0x3C, (u16) DS_FIELD_R(u16, arg2, 0));
    DS_FIELD_W(u16, arg0, 0x3E, (u16) DS_FIELD_R(u16, arg2, 2));
    DS_FIELD_W(u16, arg0, 0x40, (u16) DS_FIELD_R(u16, arg2, 4));
    DS_FIELD_W(u16, arg0, 0x42, (u16) DS_FIELD_R(u16, arg2, 6));
    DS_FIELD_W(s8, arg0, 0x44, 1);
    DS_FIELD_W(s8, arg0, 0x45, 1);
}
