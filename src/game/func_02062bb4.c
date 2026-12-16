/* Converted from lsw2-cpp (func_02062bb4) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

u32 func_02062bb4(void) {
    ds_ptr st = DS_FIELD_R(ds_ptr, DS_ADDR(data_02104344), 0x10);
    ds_ptr p  = st;          /* write cursor, state[0].. */
    ds_ptr q  = st + 8;      /* read cursor, state[2]..  */
    ds_ptr e  = st + 0x634;  /* read cursor, state[397] */
    u32 a;
    u32 b;
    u32 x;
    s32 n;

    if (DS_FIELD_R(s32, DS_ADDR(data_02104344), 0x8) < -1) {
        game_rng_init_table(DS_FIELD_R(s32, DS_ADDR(data_02104344), 0x1C));
    }
    DS_FIELD_W(s32, DS_ADDR(data_02104344), 0x8, 0x26F);
    DS_FIELD_W(ds_ptr, DS_ADDR(data_02104344), 0xC, st + 4);
    a = DS_FIELD_R(u32, st, 0);
    b = DS_FIELD_R(u32, st, 4);

    n = 0xE4;
    while (--n) {
        u32 y = (a & 0x80000000u) | (b & 0x7fffffffu);
        x = DS_FIELD_R(u32, e, 0) ^ (y >> 1) ^ ((b & 1u) ? 0x9908B0DFu : 0u);
        DS_FIELD_W(u32, p, 0, x);
        a = b;
        b = DS_FIELD_R(u32, q, 0);
        p += 4;
        q += 4;
        e += 4;
    }

    e = st;
    n = 0x18D;
    while (--n) {
        u32 y = (a & 0x80000000u) | (b & 0x7fffffffu);
        x = DS_FIELD_R(u32, e, 0) ^ (y >> 1) ^ ((b & 1u) ? 0x9908B0DFu : 0u);
        DS_FIELD_W(u32, p, 0, x);
        a = b;
        b = DS_FIELD_R(u32, q, 0);
        p += 4;
        q += 4;
        e += 4;
    }

    /* Final step: store the generated word at state[623], then temper state[0]. */
    x = DS_FIELD_R(u32, st, 0);
    {
        u32 y = (a & 0x80000000u) | (x & 0x7fffffffu);
        u32 v = DS_FIELD_R(u32, e, 0) ^ (y >> 1) ^ ((x & 1u) ? 0x9908B0DFu : 0u);
        DS_FIELD_W(u32, p, 0, v);
    }
    x ^= x >> 11;
    x ^= 0x9D2C5680u & (x << 7);
    x ^= 0xEFC60000u & (x << 15);
    x ^= x >> 18;
    return x;
}
