/* Converted from lsw2-cpp (func_020ab704) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

s32 func_020ab704(ds_ptr a0, u32 a1) {
    s32 *t  = DS_FIELD_R(s32, a0, 0xc);
    u16 off = DS_FIELD_R(u16, t, 0x34);
    s32 v   = DS_FIELD_R(s32, t, 0x2c);
    u8 *row = (u8 *) t + off;
    u8 flag = DS_FIELD_R(u8, row, 1);
    s32 res = ((v & 0xffff0000) >> 16) * 8;
    u16 idx;
    u16 stride;
    u16 e0;
    u16 e1;
    s32 e0x;
    u8 *base;

    if (flag == 1) {
        return res;
    }
    idx    = DS_FIELD_R(u16, row, 6);
    stride = DS_FIELD_R(u16, row, idx);
    base   = row + idx;
    e0     = DS_FIELD_R(u16, base + stride * a1, 4);
    e0x    = e0 * 8;
    if (a1 + 1 >= (u32) flag) {
        res -= e0x;
        return res;
    }
    e1 = DS_FIELD_R(u16, base + stride * (a1 + 1), 4);
    return e1 * 8 - e0x;
}
