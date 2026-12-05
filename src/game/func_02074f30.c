/* Converted from lsw2-cpp (func_02074f30) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

ds_ptr func_02074f30(ds_ptr arg0) {
    ds_ptr temp_r2 = DS_FIELD_R(ds_ptr, arg0, 0x0);
    ds_ptr temp_r1 = DS_FIELD_R(ds_ptr, temp_r2, 0x38);

    DS_FIELD_W(ds_ptr, arg0, 0x0, temp_r1);
    if (temp_r1 != 0u) {
        DS_FIELD_W(s32, temp_r1, 0x34, 0);
    }
    return temp_r2;
}
