/* Converted from lsw2-cpp (func_0201cf44) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

u32 func_0201cf44(ds_ptr arg0_va) {
    s32 *arg0 = (arg0_va != 0u) ? DS_PTR(s32, arg0_va) : NULL;
    u32 i;

    for (i = 0; i < 8; i++) {
        if (arg0[i] == 0) {
            return i;
        }
    }
    return 0xFFFF;
}
