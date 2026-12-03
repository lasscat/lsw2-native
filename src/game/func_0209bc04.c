/* Converted from lsw2-cpp (func_0209bc04) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

s16 func_0209bc04(ds_ptr arg0, s32 arg1) {
    s16 var_r3;
    u32 temp_r2;
    ds_ptr temp_r0;
    ds_ptr temp_r0_2;
    ds_ptr temp_r0_3;

    temp_r2 = DS_FIELD_R(u32, arg0, 0x34);
    var_r3  = 0;
    switch (temp_r2) {
        default:
            break;
        case 0:
            temp_r0 = arg0 + (arg1 * 2);
            var_r3  = DS_FIELD_R(s16, temp_r0, 0x1C) - DS_FIELD_R(s16, temp_r0, 0x24);
            break;
        case 1:
            var_r3 = DS_FIELD_R(s16, (arg0 + (arg1 * 2)), 0x14);
            break;
        case 2:
            var_r3 = DS_FIELD_R(s16, (arg0 + (arg1 * 2)), 0x1C);
            break;
        case 3:
            temp_r0_2 = arg0 + (arg1 * 2);
            var_r3 =
                (DS_FIELD_R(s16, temp_r0_2, 0x14) + DS_FIELD_R(s16, temp_r0_2, 0x1C)) - DS_FIELD_R(s16, temp_r0_2, 0x24);
            break;
        case 4:
            temp_r0_3 = arg0 + (arg1 * 2);
            var_r3    = DS_FIELD_R(s16, temp_r0_3, 0x14) - DS_FIELD_R(s16, temp_r0_3, 0x24);
            break;
    }
    return var_r3;
}
