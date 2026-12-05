/* Converted from lsw2-cpp (func_020754e8) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

s32 func_020754e8(s32 a0, s32 a1) {
    u32 i;
    s32 v;
    ds_ptr arr_va = DS_FIELD_R(ds_ptr, (ds_ptr) a0, 0x0);
    for (i = 0; i < DS_FIELD_R(u32, (ds_ptr) a0, 0x4); i++) {
        v = DS_FIELD_R(s32, arr_va, (u32) i << 2);
        if (v == a1) {
            return (s32) i;
        }
    }
    return 0;
}
