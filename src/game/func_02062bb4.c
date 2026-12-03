/* Converted from lsw2-cpp (func_02062bb4) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

u32 func_02062bb4(void) {
    u32 *p;
    u32 *q;
    u32 *e;
    u32 *s;
    u32 a;
    u32 b;
    u32 x;
    s32 n;

    p = DS_FIELD_R(ds_ptr, DS_ADDR(data_02104344), 0x10);
    q = DS_FIELD_R(ds_ptr, DS_ADDR(data_02104344), 0x10) + 2;
    e = DS_FIELD_R(ds_ptr, DS_ADDR(data_02104344), 0x10) + 397;
    if (DS_FIELD_R(s32, DS_ADDR(data_02104344), 8) < -1) {
        func_02062b6c(DS_FIELD_R(s32, DS_ADDR(data_02104344), 0x1C));
    }
    DS_FIELD_W(s32, DS_ADDR(data_02104344), 8, 0x26F);
    s                                      = DS_FIELD_R(ds_ptr, DS_ADDR(data_02104344), 0x10);
    DS_FIELD_W(ds_ptr, DS_ADDR(data_02104344), 0xC, s + 1);
    a                                      = s[0];
    b                                      = s[1];
    n                                      = 0xE4;
    while (--n) {
        x    = *e++ ^ (((a & 0x80000000u) | (b & 0x7fffffffu)) >> 1) ^ ((b & 1u) ? 0x9908B0DFu : 0u);
        *p++ = x;
        a    = b;
        b    = *q++;
    }
    e = DS_FIELD_R(ds_ptr, DS_ADDR(data_02104344), 0x10);
    n = 0x18D;
    while (--n) {
        x    = *e++ ^ (((a & 0x80000000u) | (b & 0x7fffffffu)) >> 1) ^ ((b & 1u) ? 0x9908B0DFu : 0u);
        *p++ = x;
        a    = b;
        b    = *q++;
    }
    x  = DS_FIELD_R(ds_ptr, DS_ADDR(data_02104344), 0x10)[0];
    *p = *e ^ (((a & 0x80000000u) | (x & 0x7fffffffu)) >> 1) ^ ((x & 1u) ? 0x9908B0DFu : 0u);
    x ^= x >> 11;
    x ^= (0x9D2C5680u & (x << 7));
    x ^= (0xEFC60000u & (x << 15));
    x ^= x >> 18;
    return x;
}
