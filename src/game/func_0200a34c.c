/* Converted from lsw2-cpp (func_0200a34c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Fx (single s32 fixed-point field) is passed by value as one s32 register. */
void func_0200a34c(ds_ptr out_va, s32 b, s32 c) {
    s32 *out = DS_PTR(s32, out_va);
    s32 nb;
    s32 d;
    s32 root;
    s32 t0;
    s32 t1;

    d    = (s32) (((s64) b * b + 0x800) >> 12) - (s32) (((s64) c * 0x4000 + 0x800) >> 12);
    root = FX_Sqrt(d);
    nb   = -b;
    t0   = (nb + root) >> 1;
    t1   = (nb - root) >> 1;
    *out = 0;
    if (t0 > 0) {
        *out = t0;
        if (t1 > 0 && t1 < t0) {
            *out = t1;
        }
    } else {
        *out = t1;
    }
}
