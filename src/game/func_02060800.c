/* Converted from lsw2-cpp (func_02060800) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* func_02060800: subtracting counterpart of func_02060710. */

static inline s32 fxmul(s32 a, s32 b) {
    return (s32) (((s64) a * b + (1 << 11)) >> 12);
}

static inline s32 tbl0(s32 v) {
    return *((s16 *) (DS_ADDR(data_020f88c4) + (((v >> 4) * 2) * 2)));
}

static inline s32 tbl1(s32 v) {
    return *((s16 *) (DS_ADDR(data_020f88c4) + ((((v >> 4) * 2) + 1) * 2)));
}

void func_02060800(ds_ptr p) {
    u16 s0;
    u16 s1;
    u16 s2;
    s32 m;

    m = fxmul(DS_FIELD_R(s32, p, 0x1c), tbl0(DS_FIELD_R(u16, &s0, 0) = DS_FIELD_R(u16, p, 0xc26)));
    DS_FIELD_W(s32, p, 0x8, DS_FIELD_R(s32, p, 0x10) - fxmul(m, tbl0(DS_FIELD_R(u16, &s1, 0) = DS_FIELD_R(u16, p, 0xc28))));
    DS_FIELD_W(s32, p, 0xc, DS_FIELD_R(s32, p, 0x14) - fxmul(m, tbl1(DS_FIELD_R(u16, &s2, 0) = DS_FIELD_R(u16, p, 0xc28))));
}
