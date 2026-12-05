/* Converted from lsw2-cpp (func_02018420) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

ds_ptr func_02018420(ds_ptr arg0, s32 arg1) {
    ds_ptr temp_r0;
    ds_ptr temp_r5;
    ds_ptr var_r1;

    if (DS_FIELD_R(u8, DS_ADDR(data_020e5d08), arg1 * 6) == 0) {
        var_r1 = DS_FIELD_R(ds_ptr, arg0, 4);
        if (var_r1 != 0) {
        loop_2:
            temp_r5 = DS_FIELD_R(ds_ptr, var_r1, 0);
            if (arg1 == DS_FIELD_R(u8, temp_r5, 6)) {
                func_02018610(temp_r5);
                return temp_r5;
            }
            var_r1 = DS_FIELD_R(ds_ptr, var_r1, 4);
            if (var_r1 == 0) {
                goto block_5;
            }
            goto loop_2;
        }
    }
block_5:
    temp_r0 = func_0205e80c(0xC, 3, 4);
    if (temp_r0 == 0) {
        return temp_r0;
    }
    return func_02018508(temp_r0, (s8)arg1);
}
