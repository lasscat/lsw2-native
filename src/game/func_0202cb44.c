/* Converted from lsw2-cpp (func_0202cb44) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

s32 func_0202cb44(ds_ptr arg0) {
    s32 var_r0;
    void *temp_r0;

    temp_r0 = DS_FIELD_R(ds_ptr, arg0, 0x24);
    if (temp_r0 != NULL) {
        var_r0 = DS_FIELD_R(s32, temp_r0, 0xC);
        if (var_r0 != 0) {
            var_r0 -= 4;
        }
        return var_r0;
    }
    return 0;
}
