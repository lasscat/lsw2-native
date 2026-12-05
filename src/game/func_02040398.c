/* Converted from lsw2-cpp (func_02040398) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

ds_ptr func_02040398(ds_ptr arg0) {
    ds_ptr var_r1;
    ds_ptr var_r1_2;
    ds_ptr temp_r0;
    ds_ptr temp_r0_2;
    ds_ptr temp_r4;
    ds_ptr var_r2;
    ds_ptr var_r2_2;

    DS_FIELD_W(ds_ptr, arg0, 0, DS_ADDR(data_020fe1ec));
    DS_FIELD_W(s32, DS_FIELD_R(ds_ptr, arg0, 4), 0x690, 0);
    temp_r4 = DS_FIELD_R(ds_ptr, arg0, 0x10);
    if (temp_r4 != 0) {
        var_r1 = DS_FIELD_R(ds_ptr, temp_r4, 0x6C);
        if (var_r1 != 0) {
            var_r2  = DS_FIELD_R(ds_ptr, var_r1, 0);
            temp_r0 = temp_r4 + 0x6C;
            if (var_r2 != temp_r0) {
                do {
                    var_r1 = var_r2 + 4;
                    var_r2 = DS_FIELD_R(ds_ptr, var_r2, 4);
                } while (var_r2 != temp_r0);
            }
            DS_FIELD_W(ds_ptr, var_r1, 0, DS_FIELD_R(ds_ptr, temp_r4, 0x70));
        }
        var_r1_2 = DS_FIELD_R(ds_ptr, temp_r4, 0x5C);
        if (var_r1_2 != 0) {
            var_r2_2  = DS_FIELD_R(ds_ptr, var_r1_2, 0);
            temp_r0_2 = temp_r4 + 0x5C;
            if (var_r2_2 != temp_r0_2) {
                do {
                    var_r1_2 = var_r2_2 + 4;
                    var_r2_2 = DS_FIELD_R(ds_ptr, var_r2_2, 4);
                } while (var_r2_2 != temp_r0_2);
            }
            DS_FIELD_W(ds_ptr, var_r1_2, 0, DS_FIELD_R(ds_ptr, temp_r4, 0x60));
        }
        func_020e47fc(temp_r4 + 0x50, 2, 4, DS_ADDR(func_02040078));
        func_0205e84c(temp_r4);
    }
    func_0205e84c(arg0);
    return arg0;
}
