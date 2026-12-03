/* Converted from lsw2-cpp (func_02090730) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

s32 func_02090730(ds_ptr arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5) {
    u8 *p                   = arg0 + 0x3e8;
    *(s32 *) (p + arg1 * 8) = arg2;
    p += arg1 * 8;
    p[5] = (u8) arg3;
    p[6] = (u8) arg4;
    p[7] = (u8) arg5;
    p[4] = 1;
    return 1;
}
