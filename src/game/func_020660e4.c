/* Converted from lsw2-cpp (func_020660e4) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_020660e4(ds_ptr arg0, s32 arg1, s32 arg2, s32 arg3, u16 arg4) {
    if (arg1 > arg3) {
        return;
    }
    MI_DmaFill16(3, DS_FIELD_R(s32, arg0, 0x1C) + ((arg1 + (arg2 << 5)) * 2), arg4, ((arg3 - arg1) + 1) * 2);
}
