/* Converted from lsw2-cpp (func_0203a6e8) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_0203a6e8(ds_ptr arg0) {
    ds_ptr temp_r0;
    ds_ptr temp_r0_2;

    if ((game_input_is_held(DS_ADDR(data_021027f8), 0xF0, DS_FIELD_R(s32, arg0, 0x14)) != 0) &&
        (DS_FIELD_R(s32, arg0, 0x18) == game_input_get_held(DS_ADDR(data_021027f8), DS_FIELD_R(s32, arg0, 0x14)))) {
        temp_r0 = DS_FIELD_R(ds_ptr, arg0, 0x10);
        if (temp_r0 == 0) {
            return;
        }
        if (DS_FIELD_R(s32, temp_r0, 0x194) != 0) {
            return;
        }
        goto block_6;
    }
block_6:
    DS_FIELD_W(s8, arg0, 0xD, 4);
    temp_r0_2                  = DS_FIELD_R(ds_ptr, arg0, 0x10);
    if (DS_FIELD_R(s32, temp_r0_2, 0x194) == 0) {
        return;
    }
    DS_VCALL(temp_r0_2, 0x3C, s32(*)(ds_ptr, s32), temp_r0_2, DS_FIELD_R(s32, arg0, 4));
}
