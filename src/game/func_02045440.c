/* Converted from lsw2-cpp (func_02045440) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

ds_ptr func_02045440(ds_ptr arg0) {
    u8 temp_r1;
    ds_ptr var_r1;
    ds_ptr temp_r0;
    ds_ptr temp_r0_2;
    ds_ptr var_r2;

    DS_FIELD_W(ds_ptr, arg0, 0, DS_ADDR(data_020fe2d0));
    temp_r0                        = DS_FIELD_R(ds_ptr, arg0, 4);
    temp_r1                        = DS_FIELD_R(u8, temp_r0, 0x6C4);
    if ((temp_r1 & 4) || (!(temp_r1 & 1) && !(temp_r1 & 2))) {
        func_0200c848((s32)temp_r0, 5);
        func_0200c848(DS_FIELD_R(ds_ptr, arg0, 4), 4);
    }
    var_r1 = DS_FIELD_R(ds_ptr, arg0, 0x14);
    if (var_r1 != 0) {
        var_r2    = DS_FIELD_R(ds_ptr, var_r1, 0);
        temp_r0_2 = (u32)arg0 + 0x14;
        if (var_r2 != temp_r0_2) {
            do {
                var_r1 = (u32)var_r2 + 4;
                var_r2 = DS_FIELD_R(ds_ptr, var_r2, 4);
            } while (var_r2 != temp_r0_2);
        }
        DS_FIELD_W(ds_ptr, var_r1, 0, DS_FIELD_R(ds_ptr, arg0, 0x18));
    }
    func_0205e84c(arg0);
    return arg0;
}
