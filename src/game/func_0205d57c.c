/* Converted from lsw2-cpp (func_0205d57c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_0205d57c(ds_ptr arg0, ds_ptr arg1, ds_ptr arg2) {
    void *var_r0;
    ds_ptr var_r4;

    var_r4 = arg2;
    if (var_r4 == NULL) {
        var_r4 = DS_FIELD_R(ds_ptr, arg0, 8);
    }
    if (func_0205d66c(arg0, arg1) != 0) {
        return;
    }
    var_r0 = DS_FIELD_R(ds_ptr, var_r4, 4);
    if (var_r0 != NULL) {
        do {
            var_r4 = var_r0;
            var_r0 = DS_FIELD_R(ds_ptr, var_r0, 4);
        } while (var_r0 != NULL);
    }
    DS_FIELD_W(ds_ptr, arg1, 8, var_r4);
    DS_FIELD_W(s32, arg1, 4, 0);
    DS_FIELD_W(ds_ptr, var_r4, 4, arg1);
    if (var_r4 == DS_FIELD_R(ds_ptr, arg0, 8)) {
        DS_FIELD_W(ds_ptr, arg0, 8, arg1);
    }
}
