/* Converted from lsw2-cpp (func_0205d66c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

s32 func_0205d66c(ds_ptr arg0, ds_ptr arg1) {
    s32 var_r2;

    if (DS_FIELD_R(ds_ptr, arg0, 4) == NULL) {
        var_r2 = 1;
    } else {
        var_r2 = 0;
    }
    if (var_r2 != 0) {
        DS_FIELD_W(ds_ptr, arg0, 8, arg1);
        DS_FIELD_W(ds_ptr, arg0, 4, arg1);
        DS_FIELD_W(s32, arg1, 4, 0);
        DS_FIELD_W(s32, arg1, 8, 0);
    }
    return var_r2;
}
