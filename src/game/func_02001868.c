/* Converted from lsw2-cpp (func_02001868) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

ds_ptr func_02001868(ds_ptr arg0) {
    s32 temp_r1;
    s32 var_r2;
    ds_ptr temp_r0;

    DS_FIELD_W(ds_ptr, arg0, 0, DS_ADDR(data_020fcc68));
    if (DS_FIELD_R(s32, arg0, 8) & 0x80000000) {
        var_r2 = 0;
    } else {
        var_r2 = 1;
    }
    temp_r0 = DS_ADDR(data_021019f4) + var_r2 * 0x38;
    DS_VCALL(temp_r0, 0xC, s32(*)(ds_ptr, ds_ptr), temp_r0, arg0);
    temp_r1 = DS_FIELD_R(s32, arg0, 8);
    if ((temp_r1 & 4) == 4) {
        if (temp_r1 & 0x80000000) {
            var_r2 = 0;
        } else {
            var_r2 = 1;
        }
        temp_r0 = DS_ADDR(data_02101a64) + var_r2 * 0x38;
        DS_VCALL(temp_r0, 0xC, s32(*)(ds_ptr, ds_ptr), temp_r0, arg0);
    }
    func_020bba04(arg0 + 4);
    func_0205e84c(arg0);

    return arg0;
}
