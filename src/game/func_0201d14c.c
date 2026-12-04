/* Converted from lsw2-cpp (func_0201d14c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_0201d14c(ds_ptr arg0) {
    s32 var_r0_2;
    ds_ptr var_r0;
    ds_ptr res1;
    ds_ptr res2;
    ds_ptr g_ptr;

    if (DS_FIELD_R(ds_ptr, arg0, 0x1C8u) != 0u) {
        return;
    }
    var_r0 = func_0205e80c(0x3A0u, 3u, 4);
    if (var_r0 != 0u) {
        var_r0 = func_020bbfe8(var_r0);
    }
    DS_FIELD_W(ds_ptr, arg0, 0x1C8u, var_r0);
    res1 = func_0205ab44(0x1137u);
    func_020bbeb0(DS_FIELD_R(ds_ptr, arg0, 0x1C8u), res1);
    res2 = func_0205ab58(0x224u);
    func_020bbf78(DS_FIELD_R(ds_ptr, arg0, 0x1C8u), 0x224, (s32)res2, 0);
    g_ptr = DS_GLOBAL(ds_ptr, data_02102900);
    if (g_ptr != 0u) {
        var_r0_2 = DS_FIELD_R(s32, g_ptr, 4u);
    } else {
        var_r0_2 = 0;
    }
    if (var_r0_2 != 9) {
        DS_FIELD_W(u8, DS_FIELD_R(ds_ptr, arg0, 0x1C8u), 0x39Cu, 0u);
    }
}
