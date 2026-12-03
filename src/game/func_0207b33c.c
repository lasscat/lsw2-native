/* Converted from lsw2-cpp (func_0207b33c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

s32 func_0207b33c(ds_ptr arg0) {
    u8 temp_r0;

    temp_r0 = DS_FIELD_R(u8, arg0, 0x6BB);
    if ((temp_r0 != 9) && (temp_r0 != 0x12) && (temp_r0 != 0x17) && (temp_r0 != 0x20) && (temp_r0 != 0x32) &&
        (temp_r0 != 0x35) && (temp_r0 != 0x36) && (temp_r0 != 0x37) && (temp_r0 != 0x3B)) {
        return 1;
    }
    return 0;
}
