/* Converted from lsw2-cpp (func_02093bd8) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

s32 func_02093bd8(s32 arg0) {
    s32 var_r1;
    s32 var_r0;
    u8 var_field;

    if (!(DS_GLOBAL(s32, data_027e02a8) & 0x30) && (game_input_is_just_pressed(DS_ADDR(data_021027f8), 8, 4) != 0)) {
        var_field = DS_FIELD_R(u8, DS_FIELD_R(ds_ptr, (arg0 + (DS_FIELD_R(u8, DS_ADDR(data_021027f8), 0x2A) * 4)), 0x4C), 0x5D6);
        if (DS_FIELD_R(ds_ptr, DS_ADDR(data_02102900), 4) != 0u) {
            var_r1 = DS_FIELD_R(s32, DS_FIELD_R(ds_ptr, DS_ADDR(data_02102900), 4), 4);
        } else {
            var_r1 = 0;
        }
        if ((var_r1 == 0x30) && (var_field == 0)) {
            return 1;
        }
        if (DS_FIELD_R(ds_ptr, DS_ADDR(data_02102900), 4) != 0u) {
            var_r0 = DS_FIELD_R(s32, DS_FIELD_R(ds_ptr, DS_ADDR(data_02102900), 4), 4);
        } else {
            var_r0 = 0;
        }
        if (var_r0 == 0x35) {
            return 1;
        }
    }
    return 0;
}
