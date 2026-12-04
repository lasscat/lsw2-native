/* Converted from lsw2-cpp (func_0205a3b0) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_0205a3b0(ds_ptr a0, s32 a1, ds_ptr a2_va, s32 a3) {
    u16 *a2 = (a2_va != 0u) ? DS_PTR(u16, a2_va) : NULL;
    ds_ptr src = (u32)(a0 + ((u32)a1 << 5));
    s32 i;
    for (i = 0; i < 16; i += 2) {
        a2[0] = *DS_PTR(u16, (u32)(src + ((u32)i << 1)));
        a2[1] = *DS_PTR(u16, (u32)(src + ((u32)(i + 1) << 1)));
        a2 += a3;
    }
}
