/* Converted from lsw2-cpp (func_0203aff8) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

ds_ptr func_0203aff8(ds_ptr arg0, s32 arg1, ds_ptr arg2) {
    DS_FIELD_W(ds_ptr, arg0, 0, DS_ADDR(data_020fdbc4));
    DS_FIELD_W(s32, arg0, 4, arg1);
    DS_FIELD_W(s8, arg0, 0xC, 0);
    DS_FIELD_W(s8, arg0, 0xD, 0);
    DS_FIELD_W(ds_ptr, arg0, 0, DS_ADDR(data_020fe168));
    DS_FIELD_W(ds_ptr, arg0, 0x10, arg2);
    DS_FIELD_W(s32, arg0, 0x1C, 0x276);
    DS_FIELD_W(s32, arg0, 0x20, 0);
    func_0201c778(arg0 + 0x24);
    DS_FIELD_W(s32, arg0, 0x18, (s32) DS_FIELD_R(u8, DS_FIELD_R(ds_ptr, arg0, 0x10), 0x5DA));
    return arg0;
}
