/* Converted from lsw2-cpp (func_02021110) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_02021110(ds_ptr arg0, ds_ptr arg1) {
    void **var_r1;
    void **var_r3;
    ds_ptr temp_r2;
    void *var_ip;

    var_r1 = arg1;
    if (DS_FIELD_R(u8, arg0, 0x1BC) != 0) {
        return;
    }
    var_r3 = DS_FIELD_R(ds_ptr, arg0, 0x1D0);
    if (var_r1 != NULL) {
        var_r1 += 1;
    }
    if (var_r3 != NULL) {
        var_ip  = *var_r3;
        temp_r2 = arg0 + 0x1D0;
        if (var_ip != temp_r2) {
            do {
                var_r3 = var_ip + 4;
                var_ip = DS_FIELD_R(ds_ptr, var_ip, 4);
            } while (var_ip != temp_r2);
        }
        *var_r3 = DS_FIELD_R(ds_ptr, arg0, 0x1D4);
    }
    if (var_r1 != NULL) {
        DS_FIELD_W(ds_ptr, arg0, 0x1D0, var_r1);
        DS_FIELD_W(ds_ptr, arg0, 0x1D4, (void *) *var_r1);
        *var_r1                          = arg0 + 0x1D0;
    } else {
        DS_FIELD_W(ds_ptr, arg0, 0x1D0, NULL);
        DS_FIELD_W(ds_ptr, arg0, 0x1D4, NULL);
    }
    DS_FIELD_W(u8, arg0, 0x1BC, 1U);
}
