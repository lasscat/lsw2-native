/* Converted from lsw2-cpp (func_0209b61c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

ds_ptr func_0209b61c(ds_ptr arg0) {
    func_02062694(arg0, 0, 0);
    DS_FIELD_W(ds_ptr, arg0, 0, DS_ADDR(data_020ffa78));
    DS_FIELD_W(s8, arg0, 6, 0);
    DS_FIELD_W(s32, arg0, 8, 0);
    DS_FIELD_W(s32, arg0, 0x10, 0);
    DS_FIELD_W(s32, arg0, 0x34, 0);
    DS_FIELD_W(s32, arg0, 0x38, 0x80000000);
    DS_FIELD_W(s8, arg0, 0x40, 5);
    DS_FIELD_W(s8, arg0, 0x41, -1);
    DS_FIELD_W(s8, arg0, 0x42, 0);
    DS_FIELD_W(s32, arg0, 0x44, 0);
    DS_FIELD_W(s32, arg0, 0x48, 0);
    DS_FIELD_W(s32, arg0, 0x4C, 0);
    DS_FIELD_W(s8, arg0, 0x50, 0);
    DS_FIELD_W(s16, arg0, 0xB2, 0);
    func_0205e624(arg0 + 0x14, 0, 8);
    func_0205e624(arg0 + 0x1C, 0, 8);
    func_0205e624(arg0 + 0x24, 0, 8);
    func_0205e624(arg0 + 0x51, 0, 0x60);
    DS_FIELD_W(s32, arg0, 0x3C, 0x12C);
    func_0209b6e4(arg0);
    return arg0;
}
