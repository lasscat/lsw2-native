/* Converted from lsw2-cpp (func_020ab65c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reads a packed 32-bit value and returns the product of its two 11-bit fields. */
s32 func_020ab65c(s32 a0, s32 a1) {
    s32 *t   = DS_FIELD_R(s32, a0, 0xc);
    u16 idx  = DS_FIELD_R(u16, t, 0x42);
    u8 *base = (u8 *) t + 0x3c;
    u16 v    = DS_FIELD_R(u16, base + idx, 0);
    u32 val  = DS_FIELD_R(u32, (s32) (base + idx) + v * a1 + 8, 0);
    return (u16) (val & 0x7ff) * (((val & (0x7ff << 11)) << 5) >> 16);
}
