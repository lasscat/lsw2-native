/* Converted from lsw2-cpp (func_020ab65c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reads a packed 32-bit value and returns the product of its two 11-bit fields. */
s32 func_020ab65c(s32 a0, s32 a1) {
    ds_ptr t    = DS_FIELD_R(ds_ptr, a0, 0xc);
    u16 idx     = DS_FIELD_R(u16, t, 0x42);
    ds_ptr base = t + 0x3cu;
    u16 v       = DS_FIELD_R(u16, base, idx);
    u32 val     = DS_FIELD_R(u32, base + (u32) idx + (u32) v * (u32) a1 + 8u, 0);
    return (u16) (val & 0x7ff) * (((val & (0x7ff << 11)) << 5) >> 16);
}
