/* Converted from lsw2-cpp (func_020658c8) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

u8 func_020658c8(ds_ptr arg0, ds_ptr arg1_va) {
    u8 *arg1 = (arg1_va != 0u) ? DS_PTR(u8, arg1_va) : NULL;
    u8 var_r2;

    var_r2 = 0;
    if (*arg1 != 0) {
        var_r2 = DS_FIELD_R(u8, DS_FIELD_R(ds_ptr, arg0, 4), 8);
    }
    return var_r2;
}
