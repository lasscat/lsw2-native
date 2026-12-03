/* Converted from lsw2-cpp (func_020660c0) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_020660c0(ds_ptr arg0, s32 arg1, s32 arg2, s32 arg3, u16 arg4) {
    MI_DmaFill16(3, DS_FIELD_R(s32, arg0, 0x1C) + ((arg1 + (arg2 << 5)) * 2), arg4, arg3 * 2);
}
