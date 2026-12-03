/* Converted from lsw2-cpp (func_020ab6a0) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

u32 func_020ab6a0(ds_ptr arg0, s32 arg1) {
    s32 p    = *(s32 *) (arg0 + 0xC);
    u32 idx  = *(u16 *) ((s8 *) p + 0x42);
    s32 base = p + 0x3c;
    u32 v    = *(u16 *) ((u8 *) base + idx);
    u32 w    = *(u32 *) ((u8 *) base + idx + v * arg1 + 4);
    return (u32) (w << 16) >> 13;
}
