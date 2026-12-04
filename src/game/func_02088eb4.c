/* Converted from lsw2-cpp (func_02088eb4) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

s32 func_02088eb4(s32 arg0, s32 arg1) {
    ds_ptr tab;
    u32 off;
    if (arg1 == 0) {
        return 0;
    }
    tab = (u32)arg0 + 0xC8u + 0x2800u;
    off = (u32)arg1 * 10u;
    if (DS_FIELD_R(s16, tab, off) == 0) {
        u16 v = (u16)(DS_FIELD_R(s16, (u32)arg0 + ((u32)arg1 - 1u) * 10u, 0x28CA) + 1);
        DS_FIELD_W(u16, tab, off, v);
    }
    return DS_FIELD_R(u16, tab, off);
}
