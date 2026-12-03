/* Converted from lsw2-cpp (func_02045360) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_02045360(ds_ptr arg0, s32 arg1, s8 arg2, u8 arg3) {
    DS_FIELD_W(ds_ptr, arg0, 0, DS_ADDR(data_020fdbc4));
    DS_FIELD_W(s32, arg0, 4, arg1);
    DS_FIELD_W(s8, arg0, 0xC, 0);
    DS_FIELD_W(s8, arg0, 0xD, 0);
    DS_FIELD_W(ds_ptr, arg0, 0, DS_ADDR(data_020fe2d0));
    DS_FIELD_W(s8, arg0, 0xE, arg2);
    DS_FIELD_W(s8, arg0, 0xF, 0);
    DS_FIELD_W(u8, arg0, 0x10, arg3);
    DS_FIELD_W(s8, arg0, 0x12, 0);
    DS_FIELD_W(s32, arg0, 0x14, 0);
    DS_FIELD_W(s32, arg0, 0x18, 0);
    if ((u32) DS_FIELD_R(u8, arg0, 0x10) > 1U) {
        DS_FIELD_W(s8, arg0, 0x11, 1);
        return;
    }
    DS_FIELD_W(s8, arg0, 0x11, 0);
}
