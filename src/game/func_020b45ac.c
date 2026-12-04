/* Converted from lsw2-cpp (func_020b45ac) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_020b45ac(s32 arg0) {
    ds_ptr var_r5;
    s32 var_r4;
    s32 var_r6;
    ds_ptr temp_r0;

    if (arg0 == 4) {
        var_r4 = 0;
        do {
            func_020b45ac(var_r4);
            var_r4 += 1;
        } while (var_r4 < 3);
        return;
    }
    temp_r0 = DS_FIELD_R(ds_ptr, DS_ADDR(data_0210dafc), (u32)arg0 * 4);
    if (temp_r0 == 0) {
        return;
    }
    var_r5        = DS_ADDR(data_0210dc2f);
    DS_GLOBAL(ds_ptr, data_0210daf0) = temp_r0;
    var_r6        = 0xF;
    do {
        if (DS_FIELD_R(u8, DS_GLOBAL(ds_ptr, data_0210daf0), 0x39) == DS_FIELD_R(u8, var_r5, 4)) {
            func_020b82e8((u8) var_r6);
        }
        var_r5 -= 1;
        var_r6 -= 1;
    } while ((s32) var_r6 >= 0);
}
