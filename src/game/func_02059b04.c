/* Converted from lsw2-cpp (func_02059b04) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_02059b04(void) {
    s32 var_r0;

    if (DS_GLOBAL(ds_ptr, data_02102900) != NULL) {
        var_r0 = DS_FIELD_R(s32, data_02102900, 4);
    } else {
        var_r0 = 0;
    }
    if (var_r0 == 4) {
        DS_FIELD_W(s8, data_02102900, 0xBC, 1);
    }
}
