/* Converted from lsw2-cpp (func_0205d5e0) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_0205d5e0(ds_ptr arg0, ds_ptr arg1) {
    ds_ptr temp_r4;

    temp_r4 = DS_FIELD_R(ds_ptr, arg0, 4);
    if (func_0205d66c(arg0, arg1) != 0) {
        return;
    }
    DS_FIELD_W(s32, arg1, 8, 0);
    DS_FIELD_W(ds_ptr, arg1, 4, temp_r4);
    DS_FIELD_W(ds_ptr, temp_r4, 8, arg1);
    DS_FIELD_W(ds_ptr, arg0, 4, arg1);
}
