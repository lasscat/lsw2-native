/* Converted from lsw2-cpp (func_02033d68) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_02033d68(ds_ptr a0, s32 a1, ds_ptr a2, s32 a3, u16 a4, ...) {
    DS_FIELD_W(ds_ptr, a0, 0x0, DS_ADDR(data_020fdbc4));
    DS_FIELD_W(s32, a0, 0x4, a1);
    DS_FIELD_W(u8, a0, 0xc, 0);
    DS_FIELD_W(u8, a0, 0xd, 0);
    DS_FIELD_W(ds_ptr, a0, 0x0, DS_ADDR(data_020fdeec));
    DS_FIELD_W(s32, a0, 0x10, DS_FIELD_R(s32, a2, 0x0));
    DS_FIELD_W(s32, a0, 0x14, DS_FIELD_R(s32, a2, 0x4));
    DS_FIELD_W(s32, a0, 0x18, DS_FIELD_R(s32, a2, 0x8));
    DS_FIELD_W(s32, a0, 0x1c, 0);
    DS_FIELD_W(s32, a0, 0x20, 0);
    DS_FIELD_W(s32, a0, 0x24, 0);
    DS_FIELD_W(s32, a0, 0x28, 0);
    DS_FIELD_W(s32, a0, 0x2c, a3);
    DS_FIELD_W(u16, a0, 0x30, a4);
}
