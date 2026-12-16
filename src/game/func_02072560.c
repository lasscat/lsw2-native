/* Converted from lsw2-cpp (func_02072560) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

ds_ptr func_02072560(ds_ptr arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    s32 temp_r0;

    DS_FIELD_W(ds_ptr, arg0, 0, DS_ADDR(data_020fe6d0));
    DS_FIELD_W(s32, arg0, 4, arg1);
    DS_FIELD_W(s32, arg0, 8, arg2);
    DS_FIELD_W(s32, arg0, 0xC, arg3);
    DS_FIELD_W(s32, arg0, 0x10, arg4);
    DS_FIELD_W(s32, arg0, 0x14, 0);
    DS_FIELD_W(s32, arg0, 0x18, 0);
    DS_FIELD_W(s32, arg0, 0x1C, 0);
    DS_FIELD_W(s32, arg0, 0x20, 0);
    DS_FIELD_W(s32, arg0, 0x24, 0);
    DS_FIELD_W(ds_ptr, arg0, 0, DS_ADDR(data_020feb50));
    DS_FIELD_W(s8, arg0, 0x30, 0);
    temp_r0                        = game_heap_alloc(0xE0, 3, 4);
    DS_FIELD_W(s32, arg0, 0x28, temp_r0);
    DS_FIELD_W(s32, arg0, 0x2C, (s32) ((temp_r0 + 0x1F) & ~0x1F));
    return arg0;
}
