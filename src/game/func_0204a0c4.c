/* Converted from lsw2-cpp (func_0204a0c4) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

ds_ptr func_0204a0c4(ds_ptr arg0) {
    s32 temp_r0;
    s32 temp_r5;
    s32 var_r2;
    ds_ptr temp_r1;
    ds_ptr var_r3;

    temp_r5 = DS_FIELD_R(s32, arg0, 4);
    if (temp_r5 != 0) {
        func_020aa7c0(game_camera_get(), temp_r5);
    }
    var_r2 = 0;
    if ((s32) DS_FIELD_R(u8, arg0, 0x68) > 0) {
        var_r3 = arg0;
        do {
            temp_r1 = DS_FIELD_R(ds_ptr, var_r3, 8);
            var_r2 += 1;
            temp_r0 = DS_FIELD_R(s32, temp_r1, 8);
            var_r3 += 0xC;
            DS_FIELD_W(s32, temp_r1, 8, (s32) (temp_r0 | 2));
        } while (var_r2 < (s32) DS_FIELD_R(u8, arg0, 0x68));
    }
    return arg0;
}
