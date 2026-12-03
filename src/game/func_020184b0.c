/* Converted from lsw2-cpp (func_020184b0) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_020184b0(ds_ptr arg0) {
    void *temp_r4;
    void *var_r0;

    var_r0 = DS_FIELD_R(ds_ptr, arg0, 4);
    if (var_r0 == NULL) {
        return;
    }
    do {
        temp_r4 = DS_FIELD_R(ds_ptr, var_r0, 4);
        func_02018658(DS_FIELD_R(s32, var_r0, 0));
        var_r0 = temp_r4;
    } while (temp_r4 != NULL);
}
