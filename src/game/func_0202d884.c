/* Converted from lsw2-cpp (func_0202d884) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_0202d884(ds_ptr out_va, ds_ptr a1_va, ds_ptr a2_va) {
    u32 *out = (out_va != 0u) ? DS_PTR(u32, out_va) : NULL;
    s32 *a1 = (a1_va != 0u) ? DS_PTR(s32, a1_va) : NULL;
    s32 *a2 = (a2_va != 0u) ? DS_PTR(s32, a2_va) : NULL;
    s32 v0              = a1[0] - a2[0];
    s32 v1              = a1[1] - a2[1];
    s32 v2              = a1[2] - a2[2];
    s64 d               = (s64) v0 * v0;
    d += (s64) v1 * v1;
    d += (s64) v2 * v2;

    /* ARM: SQRTCNT(0x040002B0)=1, 64-bit param (low 0x040002B8 / high 0x040002BC)
     * = d << 2, poll SQRTCNT bit 15, result = (SQRT_RESULT(0x040002B4) + 1) / 2. */
    *out = (ds_hw_sqrt64((u64)d << 2) + 1u) / 2u;
}
