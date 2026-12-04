/* Converted from lsw2-cpp (func_02063c18) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_02063c18(ds_ptr arg0) {
    ds_ptr temp_r5;
    ds_ptr var_r4;

    var_r4 = DS_FIELD_R(ds_ptr, arg0, 4);
    if (var_r4 == 0) {
        return;
    }
    do {
        temp_r5 = DS_FIELD_R(ds_ptr, var_r4, 0);
        var_r4  = DS_FIELD_R(ds_ptr, var_r4, 4);
        if (temp_r5 != 0) {
            func_02063da0(temp_r5);
            func_0205e84c(temp_r5);
        }
    } while (var_r4 != 0);
}
