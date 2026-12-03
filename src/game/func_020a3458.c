/* Converted from lsw2-cpp (func_020a3458) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_020a3458(ds_ptr arg0, s8 arg1) {
    void *temp_r4;
    void *temp_r5;
    void *var_r1;

    DS_FIELD_W(s8, arg0, 0x23F, arg1);
    var_r1                       = DS_FIELD_R(ds_ptr, arg0, 0x398);
    if (var_r1 == NULL) {
        return;
    }
    do {
        temp_r4 = DS_FIELD_R(ds_ptr, var_r1, 0);
        if ((temp_r4 != NULL) && (DS_FIELD_R(s32, temp_r4, 0x24) == 4)) {
            temp_r5 = DS_FIELD_R(ds_ptr, var_r1, 8);
            func_0205d4c8(arg0 + 0x394);
            func_0205e84c(temp_r4);
            if (temp_r5 != NULL) {
                var_r1 = DS_FIELD_R(ds_ptr, temp_r5, 4);
            } else {
                var_r1 = DS_FIELD_R(ds_ptr, arg0, 0x398);
            }
        } else {
            var_r1 = DS_FIELD_R(ds_ptr, var_r1, 4);
        }
    } while (var_r1 != NULL);
}
