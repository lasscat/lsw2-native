/* Converted from lsw2-cpp (func_020b3c1c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_020b3c1c(void) {
    s32 var_r5;
    ds_ptr temp_r2;
    ds_ptr temp_r3;

    for (var_r5 = 0; var_r5 < 3; var_r5++) {
        temp_r2 = DS_FIELD_R(ds_ptr, DS_ADDR(data_0210daf4), (u32)((var_r5 + 2) * 4));
        if ((temp_r2 != 0) && (DS_FIELD_R(u8, temp_r2, 0x25) == 1)) {
            DS_GLOBAL(ds_ptr, data_0210daf0)                   = temp_r2;
            DS_FIELD_W(s16, temp_r2, 0x20, (s16) (DS_FIELD_R(s16, temp_r2, 0x20) - DS_FIELD_R(u8, temp_r2, 0x2B)));
            while (((temp_r3 = DS_GLOBAL(ds_ptr, data_0210daf0)) != 0) && ((s32) DS_FIELD_R(s16, temp_r3, 0x20) <= 0)) {
                DS_FIELD_W(s16, temp_r3, 0x20, (s16) (DS_FIELD_R(s16, temp_r3, 0x20) + 0x96));
                func_020b462c(var_r5);
            }
        }
    }
    DS_GLOBAL(ds_ptr, data_0210daf0) = 0;
}
