/* Converted from lsw2-cpp (func_020513e8) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

s32 func_020513e8(ds_ptr arg0) {
    s32 temp_r0;

    temp_r0 = func_0205e80c(0xC, 0, 4);
    if (temp_r0 != 0) {
        func_0209413c(temp_r0, DS_FIELD_R(u16, arg0, 8), DS_FIELD_R(u8, arg0, 0xB), DS_FIELD_R(u8, arg0, 0xC), 1);
    }
    return 0;
}
