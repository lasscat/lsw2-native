/* Converted from lsw2-cpp (func_02083358) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

s32 func_02083358(ds_ptr p, s32 v) {
    s32 i;
    s32 n;
    if (v == 0x26 || v >= 0x28 || v == 0x27) {
        return -1;
    }
    n = DS_FIELD_R(s32, p, 0x160);
    i = 0;
    while (i < n && DS_FIELD_R(u8, DS_FIELD_R(ds_ptr, p, 0x15c), (u32)i) != v) {
        i++;
    }
    if (i >= n) {
        return -1;
    }
    return i;
}
