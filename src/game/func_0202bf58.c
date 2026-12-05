/* Converted from lsw2-cpp (func_0202bf58) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

ds_ptr func_0202bf58(ds_ptr arg0) {
    ds_ptr temp_r0;
    ds_ptr temp_r0_2;
    ds_ptr temp_r1;
    ds_ptr var_r2;
    ds_ptr var_r3;

    DS_FIELD_W(ds_ptr, arg0, 0, DS_ADDR(data_020fdc0c));
    func_0205e84c(DS_FIELD_R(s32, arg0, 0x1C));
    DS_FIELD_W(s32, arg0, 0x1C, 0);
    temp_r0 = DS_FIELD_R(ds_ptr, arg0, 0x24);
    if (temp_r0 != 0) {
        var_r2 = DS_FIELD_R(ds_ptr, temp_r0, 0xC);
        if (var_r2 != 0) {
            var_r3  = DS_FIELD_R(ds_ptr, var_r2, 0);
            temp_r1 = (u32)temp_r0 + 0xC;
            if (var_r3 != temp_r1) {
                do {
                    var_r2 = (u32)var_r3 + 4;
                    var_r3 = DS_FIELD_R(ds_ptr, var_r3, 4);
                } while (var_r3 != temp_r1);
            }
            DS_FIELD_W(ds_ptr, var_r2, 0, DS_FIELD_R(ds_ptr, temp_r0, 0x10));
        }
        func_0205e84c(temp_r0);
    }
    DS_FIELD_W(ds_ptr, arg0, 0x24, 0);
    temp_r0_2 = DS_FIELD_R(ds_ptr, arg0, 0x18);
    if (temp_r0_2 != 0) {
        DS_VCALL(temp_r0_2, 0x4, void (*)(ds_ptr), temp_r0_2);
    }
    DS_FIELD_W(ds_ptr, arg0, 0x18, 0);
    func_0202c354(arg0);
    func_0205d874(arg0);
    func_0205e84c(arg0);
    return arg0;
}
