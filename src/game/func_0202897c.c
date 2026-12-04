/* Converted from lsw2-cpp (func_0202897c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

ds_ptr func_0202897c(ds_ptr arg0) {
    ds_ptr p18;
    ds_ptr var_r1;
    ds_ptr temp_r0;
    ds_ptr var_r2;

    func_02028f04(arg0);
    p18 = DS_FIELD_R(ds_ptr, arg0, 0x18);
    if (p18 != 0u) {
        func_020b973c(p18);
        DS_FIELD_W(ds_ptr, arg0, 0x18, 0u);
    }
    var_r1 = DS_FIELD_R(ds_ptr, arg0, 8);
    if (var_r1 != 0u) {
        var_r2  = DS_FIELD_R(ds_ptr, var_r1, 0);
        temp_r0 = arg0 + 8u;
        if (var_r2 != temp_r0) {
            do {
                var_r1 = var_r2 + 4u;
                var_r2 = DS_FIELD_R(ds_ptr, var_r2, 4);
            } while (var_r2 != temp_r0);
        }
        DS_FIELD_W(ds_ptr, var_r1, 0, DS_FIELD_R(ds_ptr, arg0, 0xC));
    }
    return arg0;
}
