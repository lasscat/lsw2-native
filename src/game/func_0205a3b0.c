/* Converted from lsw2-cpp (func_0205a3b0) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_0205a3b0(ds_ptr a0, s32 a1, ds_ptr a2_va, s32 a3) {
    u16 *a2 = (a2_va != 0u) ? DS_PTR(u16, a2_va) : NULL;
    u16 *src = (u16 *) (a0 + a1 * 32);
    s32 i;
    for (i = 0; i < 16; i += 2) {
        a2[0] = src[i];
        a2[1] = src[i + 1];
        a2 += a3;
    }
}
