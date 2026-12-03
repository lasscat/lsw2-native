/* Converted from lsw2-cpp (func_0202897c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

ds_ptr func_0202897c(ds_ptr arg0) {
    void **var_r1;
    ds_ptr temp_r0;
    void *var_r2;

    func_02028f04();
    if (DS_FIELD_R(s32, arg0, 0x18) != 0) {
        func_020b973c();
        DS_FIELD_W(s32, arg0, 0x18, 0);
    }
    var_r1 = DS_FIELD_R(ds_ptr, arg0, 8);
    if (var_r1 != NULL) {
        var_r2  = *var_r1;
        temp_r0 = arg0 + 8;
        if (var_r2 != temp_r0) {
            do {
                var_r1 = var_r2 + 4;
                var_r2 = DS_FIELD_R(ds_ptr, var_r2, 4);
            } while (var_r2 != temp_r0);
        }
        *var_r1 = DS_FIELD_R(ds_ptr, arg0, 0xC);
    }
    return arg0;
}
