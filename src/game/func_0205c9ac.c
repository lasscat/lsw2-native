/* Converted from lsw2-cpp (func_0205c9ac) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

ds_ptr func_0205c9ac(ds_ptr a0_va) {
    s32 *a0 = (a0_va != 0u) ? DS_PTR(s32, a0_va) : NULL;
    u32 i;
    s32 zero = 0;
    for (i = 0; i < 5; i++) {
        if (a0[i] != 0) {
            func_0205e84c(a0[i]);
        }
        a0[i] = zero;
    }
    return a0_va;
}
