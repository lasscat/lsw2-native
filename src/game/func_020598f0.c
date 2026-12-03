/* Converted from lsw2-cpp (func_020598f0) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_020598f0(void) {
    s32 var_r0;

    if (DS_GLOBAL(ds_ptr, data_02102900) != NULL) {
        var_r0 = DS_FIELD_R(s32, data_02102900, 4);
    } else {
        var_r0 = 0;
    }
    if (var_r0 != 4) {
        return;
    }
    func_02060158(DS_ADDR(data_02102900), 0, 0x14, 1, 0);
}
