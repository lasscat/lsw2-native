/* Converted from lsw2-cpp (func_02075614) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_02075614(ds_ptr a0, u32 a1, s32 a2) {
    ds_ptr w    = (u32)(a0 + ((a1 >> 5) << 2));
    u32 mask = 1U << (a1 & 31);
    if (a2 != 0) {
        *DS_PTR(u32, w) |= mask;
    } else {
        *DS_PTR(u32, w) &= ~mask;
    }
}
