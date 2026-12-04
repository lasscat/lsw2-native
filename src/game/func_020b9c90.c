/* Converted from lsw2-cpp (func_020b9c90) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_020b9c90(ds_ptr arg0) {
    ds_ptr temp_r4;
    ds_ptr var_r0;

    func_020b9ab0(arg0);
    var_r0 = DS_FIELD_R(ds_ptr, arg0, 4);
    if (var_r0 == 0u) {
        return;
    }
    do {
        temp_r4 = DS_FIELD_R(ds_ptr, var_r0, 4);
        func_020b9768(DS_FIELD_R(s32, var_r0, 0));
        var_r0 = temp_r4;
    } while (temp_r4 != 0u);
}
