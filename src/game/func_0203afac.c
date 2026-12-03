/* Converted from lsw2-cpp (func_0203afac) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

ds_ptr func_0203afac(ds_ptr arg0) {
    void **var_r1;
    ds_ptr temp_r0;
    void *var_r2;

    var_r1 = DS_FIELD_R(ds_ptr, arg0, 0x10);
    if (var_r1 != NULL) {
        var_r2  = *var_r1;
        temp_r0 = arg0 + 0x10;
        if (var_r2 != temp_r0) {
            do {
                var_r1 = var_r2 + 4;
                var_r2 = DS_FIELD_R(ds_ptr, var_r2, 4);
            } while (var_r2 != temp_r0);
        }
        *var_r1 = DS_FIELD_R(ds_ptr, arg0, 0x14);
    }
    func_0205e84c(arg0);
    return arg0;
}
