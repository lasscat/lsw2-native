/* Converted from lsw2-cpp (func_0205afc0) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

ds_ptr func_0205afc0(s32 arg0, ds_ptr arg1, ds_ptr arg2, ds_ptr arg3) {
    ds_ptr var_r2;
    ds_ptr var_r3;

    var_r2 = arg2;
    var_r3 = arg3;
    if (var_r2 != 0) {
        do {
            if ((u32) DS_FIELD_R(u16, var_r2, 0xC) >= (u32) DS_FIELD_R(u16, arg1, 0)) {
                var_r3 = var_r2;
                var_r2 = DS_FIELD_R(ds_ptr, var_r2, 0);
            } else {
                var_r2 = DS_FIELD_R(ds_ptr, var_r2, 4);
            }
        } while (var_r2 != 0);
    }
    return var_r3;
}
