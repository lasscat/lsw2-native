/* Converted from lsw2-cpp (func_020832d0) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

s32 func_020832d0(s32 a0, s32 a1, s32 a2) {
    s32 *p;
    s32 count;
    s32 i;

    if (a2 == 0xfa || a2 < (s32)DS_FIELD_R(u8, DS_ADDR(data_020f0204), (u32)a1) ||
        a2 > (s32)DS_FIELD_R(u8, DS_ADDR(data_020f01fc), (u32)a1)) {
        return -1;
    }
    p     = DS_PTR(s32, (u32)a0 + (u32)a1 * 4);
    count = p[0x52];
    i     = 0;
    while (i < count && DS_FIELD_R(u8, (u32)p[0x4d], (u32)i) != a2) {
        i++;
    }
    if (i >= count) {
        return -1;
    }
    return i;
}
