/* Converted from lsw2-cpp (func_02059b04) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_02059b04(void) {
    s32 var_r0;
    ds_ptr p = DS_FIELD_R(ds_ptr, DS_ADDR(data_02102900), 0);

    if (p != 0u) {
        var_r0 = DS_FIELD_R(s32, p, 4);
    } else {
        var_r0 = 0;
    }
    if (var_r0 == 4) {
        DS_FIELD_W(u8, p, 0xbc, 1);
    }
}
