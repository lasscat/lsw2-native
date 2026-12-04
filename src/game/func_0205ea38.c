/* Converted from lsw2-cpp (func_0205ea38) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_0205ea38(s32 arg0, s32 arg1) {
    u32 i;
    u32 v;
    ds_ptr arr;
    ds_ptr p;

    for (i = 0; i < (u32)DS_FIELD_R(u16, (ds_ptr)arg0, 0x4); i++) {
        arr = DS_FIELD_R(ds_ptr, (ds_ptr)arg0, 0x0);
        p   = DS_PTR(ds_ptr, arr)[i];
        if (p == 0) {
            continue;
        }
        v = DS_FIELD_R(u32, p, 0x8);
        if (arg1 != 0) {
            v |= 1;
            DS_FIELD_W(u32, p, 0x8, v);
        } else {
            v &= ~1u;
            DS_FIELD_W(u32, p, 0x8, v);
        }
    }
}
