/* Converted from lsw2-cpp (func_0201d14c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_0201d14c(ds_ptr arg0) {
    s32 var_r0_2;
    void *var_r0;

    if (DS_FIELD_R(ds_ptr, arg0, 0x1C8) != NULL) {
        return;
    }
    var_r0 = func_0205e80c(0x3A0, 3, 4);
    if (var_r0 != NULL) {
        var_r0 = func_020bbfe8();
    }
    DS_FIELD_W(ds_ptr, arg0, 0x1C8, var_r0);
    func_020bbeb0(DS_FIELD_R(ds_ptr, arg0, 0x1C8), func_0205ab44(0x1137));
    func_020bbf78(DS_FIELD_R(ds_ptr, arg0, 0x1C8), 0x224, func_0205ab58(0x224), 0);
    if (DS_GLOBAL(ds_ptr, data_02102900) != NULL) {
        var_r0_2 = DS_FIELD_R(s32, data_02102900, 4);
    } else {
        var_r0_2 = 0;
    }
    if (var_r0_2 != 9) {
        DS_FIELD_W(s8, DS_FIELD_R(ds_ptr, arg0, 0x1C8), 0x39C, 0);
    }
}
