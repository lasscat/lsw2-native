/* Converted from lsw2-cpp (func_020047d4) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

s32 func_020047d4(ds_ptr arg0) {
    if ((*DS_PTR(u16, DS_ADDR(data_020f6bc2) + (u32)(DS_FIELD_R(u8, arg0, 0x6C3) * 0x24)) & 0x20) ==
        0x20) {
        return 1;
    }
    return 0;
}
