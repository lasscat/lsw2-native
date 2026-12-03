/* Converted from lsw2-cpp (func_0205039c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

ds_ptr func_0205039c(ds_ptr arg0) {
    DS_FIELD_W(ds_ptr, arg0, 0, DS_ADDR(data_020fcd18));
    DS_FIELD_W(s32, arg0, 4, 0);
    DS_FIELD_W(s32, arg0, 8, 0);
    DS_FIELD_W(s32, arg0, 0xC, 0);
    DS_FIELD_W(s32, arg0, 0x10, 0);
    DS_FIELD_W(s32, arg0, 0x14, 0);
    DS_FIELD_W(s32, arg0, 0x18, 0);
    DS_FIELD_W(s32, arg0, 0x1C, 0);
    DS_FIELD_W(s32, arg0, 0x20, 0);
    func_0200af88(arg0 + 0x24, -1);
    DS_FIELD_W(s8, arg0, 0x25, -1);
    DS_FIELD_W(s8, arg0, 0x26, 0);
    DS_FIELD_W(ds_ptr, arg0, 0, DS_ADDR(data_020fe4e0));
    DS_FIELD_W(s32, arg0, 0x28, 0);
    DS_FIELD_W(s32, arg0, 0x2C, 0);
    DS_FIELD_W(s32, arg0, 0x30, 0);
    DS_FIELD_W(s16, arg0, 0x34, 0);
    DS_FIELD_W(s8, arg0, 0x25, 0xB);
    return arg0;
}
