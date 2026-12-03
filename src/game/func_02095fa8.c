/* Converted from lsw2-cpp (func_02095fa8) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

s32 func_02095fa8(s32 arg0, ds_ptr arg1) {
    u8 temp_r2;

    temp_r2 = DS_FIELD_R(u8, arg1, 2);
    if (temp_r2 == 0xFF) {
        return 0;
    }
    return arg0 + 4 + (temp_r2 * 3);
}
