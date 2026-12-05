/* Converted from lsw2-cpp (func_02021110) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_02021110(ds_ptr arg0, ds_ptr arg1) {
    ds_ptr var_r1;
    ds_ptr var_r3;
    ds_ptr temp_r2;
    ds_ptr var_ip;
    ds_ptr value;

    var_r1 = arg1;
    if (DS_FIELD_R(u8, arg0, 0x1bcu) != 0) {
        return;
    }
    var_r3 = DS_FIELD_R(ds_ptr, arg0, 0x1d0u);
    if (var_r1 != 0u) {
        var_r1 += 4u;
    }
    if (var_r3 != 0u) {
        var_ip  = DS_FIELD_R(ds_ptr, var_r3, 0x0u);
        temp_r2 = arg0 + 0x1d0u;
        if (var_ip != temp_r2) {
            do {
                var_r3 = var_ip + 4u;
                var_ip = DS_FIELD_R(ds_ptr, var_ip, 0x4u);
            } while (var_ip != temp_r2);
        }
        value = DS_FIELD_R(ds_ptr, arg0, 0x1d4u);
        DS_FIELD_W(ds_ptr, var_r3, 0x0u, value);
    }
    if (var_r1 == 0u) {
        DS_FIELD_W(ds_ptr, arg0, 0x1d0u, 0u);
        DS_FIELD_W(ds_ptr, arg0, 0x1d4u, 0u);
    } else {
        DS_FIELD_W(ds_ptr, arg0, 0x1d0u, var_r1);
        value = DS_FIELD_R(ds_ptr, var_r1, 0x0u);
        DS_FIELD_W(ds_ptr, arg0, 0x1d4u, value);
        DS_FIELD_W(ds_ptr, var_r1, 0x0u, arg0 + 0x1d0u);
    }
    DS_FIELD_W(u8, arg0, 0x1bcu, 1u);
}
