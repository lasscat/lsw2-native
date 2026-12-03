/* Converted from lsw2-cpp (func_02054858) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_02054858(ds_ptr out_va, ds_ptr p, u32 a, ...) {
    s32 *out = (out_va != 0u) ? DS_PTR(s32, out_va) : NULL;
    u16 **ap = (u16 **) &p; // FAKE: same-type cast keeps p memory-resident (plain &p is promoted to a register)
    u16 *q   = p;
    u32 v;
    u32 x;
    u32 y;
    (*ap)++;
    v = *q << 16;
    v |= *(*ap)++;
    x      = (*ap)[0];
    y      = (*ap)[1];
    out[0] = x << 12;
    out[1] = y << 12;
    p += 2;
    func_0205e6e0((a << 21) + 0x6000000, p, v);
}
