/* Converted from lsw2-cpp (func_020900ec) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_020900ec(s32 a0, u32 a1, ds_ptr a2_va, ds_ptr a3_va) {
    u8 *a2 = (a2_va != 0u) ? DS_PTR(u8, a2_va) : NULL;
    u32 *a3 = (a3_va != 0u) ? DS_PTR(u32, a3_va) : NULL;
    u32 i;
    u32 mask = 1;
    for (i = 0; i < a1; i++) {
        u8 b = a2[i];
        if (b != 0xff) {
            *a3 |= mask << b;
        }
    }
}
