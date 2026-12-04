/* Converted from lsw2-cpp (func_02054858) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_02054858(ds_ptr out_va, ds_ptr p, u32 a, ...) {
    s32 *out = (out_va != 0u) ? DS_PTR(s32, out_va) : NULL;
    u32 h0;
    u32 h2;
    u32 v;
    u32 x;
    u32 y;

    h0     = DS_FIELD_R(u16, p, 0);
    x      = DS_FIELD_R(u16, p, 4);
    h2     = DS_FIELD_R(u16, p, 2);
    y      = DS_FIELD_R(u16, p, 6);
    v      = h2 | (h0 << 16);
    out[0] = x << 12;
    out[1] = y << 12;
    p += 8;
    func_0205e6e0((a << 21) + 0x6000000, p, v);
}
