/* Converted from lsw2-cpp (func_020612ac) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_020612ac(ds_ptr arg0) {
    void *var_r4;

    var_r4 = DS_FIELD_R(ds_ptr, arg0, 4);
    if (var_r4 == NULL) {
        return;
    }
    do {
        func_02062550(DS_FIELD_R(s32, var_r4, 0));
        var_r4 = DS_FIELD_R(ds_ptr, var_r4, 4);
    } while (var_r4 != NULL);
}
