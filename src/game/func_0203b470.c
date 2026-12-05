/* Converted from lsw2-cpp (func_0203b470) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_0203b470(ds_ptr arg0) {
    u32 var_r4;
    ds_ptr temp_r0;
    ds_ptr temp_r2;

    DS_FIELD_W(s8, arg0, 0xD, 0);
    temp_r0                    = DS_FIELD_R(ds_ptr, arg0, 4);
    temp_r2                    = (u32)temp_r0 + 0x60;
    if (temp_r2 != DS_ADDR(data_020ff9b4)) {
        DS_FIELD_W(s32, temp_r2, 0, (s32) DS_FIELD_R(s32, DS_ADDR(data_020ff9b4), 0));
        DS_FIELD_W(s32, temp_r2, 4, (s32) DS_FIELD_R(s32, DS_ADDR(data_020ff9b4), 4));
        DS_FIELD_W(s32, temp_r2, 8, (s32) DS_FIELD_R(s32, DS_ADDR(data_020ff9b4), 8));
    }
    var_r4                       = 0;
    DS_FIELD_W(s32, arg0, 0x1C, (s32) DS_FIELD_R(u16, DS_FIELD_R(ds_ptr, arg0, 4), 0x180));
    do {
        func_0201c858(arg0 + 0x24, var_r4,
                      DS_FIELD_R(u16, (DS_FIELD_R(s32, DS_FIELD_R(ds_ptr, arg0, 4), 0xE0) + (var_r4 * 2)), 0x16));
        var_r4 += 1;
    } while (var_r4 < 4U);
}
