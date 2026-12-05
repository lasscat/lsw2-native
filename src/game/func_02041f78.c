/* Converted from lsw2-cpp (func_02041f78) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

ds_ptr func_02041f78(ds_ptr arg0) {
    ds_ptr var_r1;
    ds_ptr temp_r0;
    ds_ptr temp_r5;
    ds_ptr var_r2;

    DS_FIELD_W(ds_ptr, arg0, 0, DS_ADDR(data_020fe21c));
    DS_FIELD_W(s32, DS_FIELD_R(ds_ptr, arg0, 4), 0x690, 0);
    temp_r5 = DS_FIELD_R(ds_ptr, arg0, 0x10);
    if (temp_r5 != 0) {
        var_r1 = DS_FIELD_R(ds_ptr, temp_r5, 0x28);
        if (var_r1 != 0) {
            var_r2  = DS_FIELD_R(ds_ptr, var_r1, 0);
            temp_r0 = (ds_ptr)((u32)temp_r5 + 0x28);
            if (var_r2 != temp_r0) {
                do {
                    var_r1 = (ds_ptr)((u32)var_r2 + 4);
                    var_r2 = DS_FIELD_R(ds_ptr, var_r2, 4);
                } while (var_r2 != temp_r0);
            }
            DS_FIELD_W(ds_ptr, var_r1, 0, DS_FIELD_R(ds_ptr, temp_r5, 0x2C));
        }
        func_020e47fc((s32)((u32)temp_r5 + 0x1C), 2, 4, DS_ADDR(func_02040078));
        func_0205e84c((s32)temp_r5);
    }
    func_0205e84c((s32)arg0);
    return arg0;
}
