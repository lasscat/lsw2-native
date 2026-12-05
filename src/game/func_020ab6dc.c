/* Converted from lsw2-cpp (func_020ab6dc) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

s32 func_020ab6dc(s32 arg0, s32 arg1) {
    ds_ptr p    = (ds_ptr)DS_FIELD_R(s32, (ds_ptr)arg0, 0xC);
    u32    idx  = DS_FIELD_R(u16, p, 0x34);
    ds_ptr base = (ds_ptr)((u32)p + idx);
    u32    j    = DS_FIELD_R(u16, base, 6);
    u32    v    = DS_FIELD_R(u16, base, j);

    return (s32)DS_FIELD_R(u16, (ds_ptr)((u32)base + j + v * (u32)arg1), 4) << 3;
}
