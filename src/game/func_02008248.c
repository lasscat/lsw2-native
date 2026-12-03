/* Converted from lsw2-cpp (func_02008248) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

s32 func_02008248(ds_ptr p_va) {
    s32 *p = DS_PTR(s32, p_va);
    s32 i;
    for (i = 0; i < 2; i++) {
        if (p[4 + i] != 0) {
            func_0205e84c((ds_ptr)p[4 + i]);
        }
        p[4 + i] = 0;
    }
    return (s32)p_va;
}
