/* Converted from lsw2-cpp (func_0205e724) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_0205e724(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    DC_StoreRange(arg1, arg3);
    if (arg4 == 0x20) {
        MI_DmaCopy32(arg0, arg1, arg2, arg3);
        return;
    }
    MI_DmaCopy16(arg0, arg1, arg2, arg3);
}
