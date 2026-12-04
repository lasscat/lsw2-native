/* Converted from lsw2-cpp (func_020ab6a0) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

u32 func_020ab6a0(ds_ptr arg0, s32 arg1) {
    u32 p    = DS_FIELD_R(u32, arg0, 0xC);
    u32 idx  = DS_FIELD_R(u16, p, 0x42);
    u32 base = p + 0x3cu;
    u32 v    = DS_FIELD_R(u16, base, idx);
    u32 w    = DS_FIELD_R(u32, base, idx + v * (u32)arg1 + 4u);
    return (u32) (w << 16) >> 13;
}
