/* Converted from lsw2-cpp (func_0203a438) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_0203a438(ds_ptr arg0) {
    ds_ptr temp_r2;
    ds_ptr var_r0;

    if (game_input_is_held((s32) DS_ADDR(data_021027f8), 1, DS_FIELD_R(s32, arg0, 0x18)) != 0) {
        var_r0 = DS_FIELD_R(ds_ptr, arg0, 0x10);
        if (var_r0 != 0) {
            var_r0 = (ds_ptr)((u32) var_r0 - 4u);
        }
        if ((DS_FIELD_R(s32, var_r0, 0x194) == 0) ||
            (temp_r2 = DS_FIELD_R(ds_ptr, arg0, 4), (DS_FIELD_R(u16, arg0, 0x1C) != DS_FIELD_R(s16, temp_r2, 0x6B6))) ||
            (DS_FIELD_R(u32, temp_r2, 8) & 0x802u)) {
            goto block_6;
        }
    } else {
    block_6:
        DS_FIELD_W(s8, arg0, 0xD, 4);
        func_0203a4c4(arg0);
    }
    DS_FIELD_W(u16, arg0, 0x1C, (u16) DS_FIELD_R(s16, DS_FIELD_R(ds_ptr, arg0, 4), 0x6B6));
}
