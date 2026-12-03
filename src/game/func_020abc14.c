/* Converted from lsw2-cpp (func_020abc14) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

s32 func_020abc14(ds_ptr arg0, s32 arg1) {
    s32 var_r3;
    void *temp_r2;
    void *var_ip;

    var_ip = DS_FIELD_R(ds_ptr, arg0, 4);
    var_r3 = 0;
    if (var_ip != NULL) {
        do {
            temp_r2 = DS_FIELD_R(ds_ptr, var_ip, 0);
            if (arg1 == DS_FIELD_R(u16, temp_r2, 0x10)) {
                var_r3 += 1;
                DS_FIELD_W(u16, temp_r2, 0x14, (u16) (DS_FIELD_R(u16, temp_r2, 0x14) | 1));
            }
            var_ip = DS_FIELD_R(ds_ptr, var_ip, 4);
        } while (var_ip != NULL);
    }
    return var_r3 + 1;
}
