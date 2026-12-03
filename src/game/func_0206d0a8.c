/* Converted from lsw2-cpp (func_0206d0a8) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_0206d0a8(ds_ptr arg0, s32 arg1) {
    ds_ptr temp_ip;

    temp_ip                       = arg0 + (arg1 << 5);
    DS_FIELD_W(s32, arg0, 0x54, (s32) DS_FIELD_R(s32, temp_ip, 0xC));
    DS_FIELD_W(s32, arg0, 0x58, (s32) DS_FIELD_R(s32, temp_ip, 0x10));
    DS_FIELD_W(u16, arg0, 0x88A, (u16) DS_FIELD_R(u16, temp_ip, 0x16));
    DS_FIELD_W(u16, arg0, 0x888, (u16) DS_FIELD_R(u16, temp_ip, 0x14));
    DS_FIELD_W(s32, arg0, 0x5C, arg1);
}
