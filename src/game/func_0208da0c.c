/* Converted from lsw2-cpp (func_0208da0c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

s32 func_0208da0c(s32 a0, ds_ptr a1_va) {
    u16 *a1 = (a1_va != 0u) ? DS_PTR(u16, a1_va) : NULL;
    u8 i;
    for (i = 0; i < 5; i++) {
        u16 v = a1[0x374 + i];
        if (v != 0xfa) {
            if (func_0208d8cc(a0, v) == 0) {
                return 0;
            }
        }
    }
    return 1;
}
