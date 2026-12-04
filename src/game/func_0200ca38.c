/* Converted from lsw2-cpp (func_0200ca38) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_0200ca38(s32 a0) {
    u32 i;
    ds_ptr p = (ds_ptr) a0;

    for (i = 0; i < 12; i++) {
        s8 v;
        DS_FIELD_W(u8, p, 0x1df, 0);
        v = DS_FIELD_R(s8, p, 0x1e1);
        if (v != -1) {
            DS_FIELD_W(u8, a0, (u32)((u32)v * 0x38u + 0x3cdu), 0);
        }
        p = (ds_ptr)((u32)p + 0x28u);
    }
}
