/* Converted from lsw2-cpp (func_020ab6c8) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

u32 func_020ab6c8(ds_ptr arg0) {
    return (u32) (DS_FIELD_R(s32, DS_FIELD_R(ds_ptr, arg0, 0xC), 0x2C) << 0x10) >> 0xD;
}
