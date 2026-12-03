/* Converted from lsw2-cpp (func_0206704c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

s32 func_0206704c(ds_ptr arg0) {
    u16 temp_r0;

    temp_r0 = DS_FIELD_R(u16, arg0, 0xC16);
    if (temp_r0 == 0) {
        return 0;
    }
    return DS_FIELD_R(s32, arg0, 0) + (func_02062a7c(0, temp_r0 - 1) * 4);
}
