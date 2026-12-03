/* Converted from lsw2-cpp (func_020bd534) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_020bd534(ds_ptr arg0, s32 arg1) {
    ds_ptr var_ip;

    DS_FIELD_W(ds_ptr, arg0, 0, DS_ADDR(data_02101168));
    DS_FIELD_W(s32, arg0, 4, 1);
    DS_FIELD_W(s32, arg0, 8, 0x3C);
    DS_FIELD_W(s32, arg0, 0xC, 0x3C);
    DS_FIELD_W(s32, arg0, 0x10, 0);
    DS_FIELD_W(s32, arg0, 0x14, 0);
    DS_FIELD_W(s32, arg0, 0x18, 0);
    DS_FIELD_W(s16, arg0, 0x1C, 0);
    DS_FIELD_W(s16, arg0, 0x1E, 0);
    DS_FIELD_W(s16, arg0, 0x20, 0);
    DS_FIELD_W(s16, arg0, 0x22, 0);
    DS_FIELD_W(s32, arg0, 0x24, 0);
    DS_FIELD_W(s32, arg0, 0x28, 0);
    DS_FIELD_W(s16, arg0, 0x2C, 0);
    DS_FIELD_W(s16, arg0, 0x2E, 0);
    DS_FIELD_W(s16, arg0, 0x30, 0);
    DS_FIELD_W(s16, arg0, 0x32, 0);
    DS_FIELD_W(s32, arg0, 0x34, 0);
    DS_FIELD_W(s32, arg0, 0x38, 0);
    DS_FIELD_W(s32, arg0, 0x3C, 0);
    DS_FIELD_W(s32, arg0, 0x40, 0);
    DS_FIELD_W(s8, arg0, 0x44, 0);
    var_ip                         = arg0 + 0x48;
    do {
        DS_FIELD_W(s32, var_ip, 0, 0);
        DS_FIELD_W(s8, var_ip, 4, 0);
        DS_FIELD_W(s8, var_ip, 6, 0);
        DS_FIELD_W(s8, var_ip, 7, 0);
        var_ip += 8;
    } while ((u32) var_ip < (u32) (arg0 + 0x60));
    DS_FIELD_W(s32, arg0, 0x60, arg1);
    DS_FIELD_W(s32, arg0, 0x64, 0);
}
