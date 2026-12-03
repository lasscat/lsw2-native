/* Converted from lsw2-cpp (func_02094278) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_02094278(ds_ptr arg0) {
    void *temp_r2;

    temp_r2 = DS_FIELD_R(ds_ptr, arg0, 0xC);
    if (DS_FIELD_R(u8, temp_r2, 0x40) != 0) {
        func_020940c4(arg0);
        return;
    }
    if ((DS_FIELD_R(s32, temp_r2, 8) & 0x802) && (arg0 != NULL)) {
        func_02062748(arg0);
        func_0205e84c(arg0);
    }
}
