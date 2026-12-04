/* Converted from lsw2-cpp (func_0207a744) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_0207a744(s32 a0) {
    s32 i;
    for (i = 0; i < 0x14; i++) {
        ds_ptr p = DS_FIELD_R(ds_ptr, (u32)a0, ((u32)(0x37 + i)) << 2);
        u32 v = DS_FIELD_R(u32, p, 8);
        DS_FIELD_W(u32, p, 8, v & ~1u);
    }
}
