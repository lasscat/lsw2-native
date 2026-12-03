/* Converted from lsw2-cpp (func_020941f0) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_020941f0(ds_ptr arg0) {
    void *temp_r2;

    temp_r2 = DS_FIELD_R(ds_ptr, arg0, 0xC);
    if (((u32) (DS_FIELD_R(u16, temp_r2, 0x14E) << 0x1E) >> 0x1F) == 1) {
        func_020940c4(arg0);
        return;
    }
    if ((DS_FIELD_R(s32, temp_r2, 8) & 0x802) && (arg0 != NULL)) {
        func_02062748(arg0);
        func_0205e84c(arg0);
    }
}
