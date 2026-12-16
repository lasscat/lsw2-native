/* Converted from lsw2-cpp (func_0203a120) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

ds_ptr func_0203a120(ds_ptr arg0) {
    s32 temp_r5;
    ds_ptr var_r1;
    ds_ptr temp_r0;
    ds_ptr var_r2;

    DS_FIELD_W(ds_ptr, arg0, 0, DS_ADDR(data_020fe0d8));
    if (DS_FIELD_R(u8, arg0, 0x24) == 0) {
        func_0203a4c4(arg0);
    }
    temp_r5 = DS_FIELD_R(s32, arg0, 0x20);
    if (temp_r5 != 0) {
        func_020aa7c0(game_camera_get(), temp_r5);
    }
    var_r1 = DS_FIELD_R(ds_ptr, arg0, 0x10);
    if (var_r1 != 0) {
        var_r2  = DS_FIELD_R(ds_ptr, var_r1, 0x0);
        temp_r0 = (u32)arg0 + 0x10;
        if (var_r2 != temp_r0) {
            do {
                var_r1 = (u32)var_r2 + 4;
                var_r2 = DS_FIELD_R(ds_ptr, var_r2, 4);
            } while (var_r2 != temp_r0);
        }
        DS_FIELD_W(ds_ptr, var_r1, 0x0, DS_FIELD_R(ds_ptr, arg0, 0x14));
    }
    func_0205e84c(arg0);
    return arg0;
}
