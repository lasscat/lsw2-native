/* Converted from lsw2-cpp (func_0207c478) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_0207c478(ds_ptr arg0, s32 arg1) {
    s32 temp_r2;

    temp_r2 = DS_FIELD_R(s32, arg0, 4);
    if (temp_r2 >= 8) {
        return;
    }
    DS_FIELD_W(s32, (arg0 + (temp_r2 * 4)), 8, arg1);
    DS_FIELD_W(s32, arg0, 4, (s32) (DS_FIELD_R(s32, arg0, 4) + 1));
}
