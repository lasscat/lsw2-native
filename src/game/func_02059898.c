/* Converted from lsw2-cpp (func_02059898) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_02059898(s32 arg0, ds_ptr arg1) {
    s32 temp_r0;
    s32 var_r1;

    temp_r0 = func_02067080(arg0, DS_FIELD_R(u8, arg1, 0), DS_FIELD_R(u8, arg1, 1));
    if (temp_r0 == 0) {
        return;
    }
    if (DS_GLOBAL(ds_ptr, data_02102900) != NULL) {
        var_r1 = DS_FIELD_R(s32, data_02102900, 4);
    } else {
        var_r1 = 0;
    }
    if (var_r1 != 4) {
        return;
    }
    func_02060158(DS_ADDR(data_02102900), 0, 0x14, 1, temp_r0);
}
