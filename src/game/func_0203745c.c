/* Converted from lsw2-cpp (func_0203745c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

s32 func_0203745c(ds_ptr a0, s32 a1, u32 a2, ...) {
    if (a1 == 8) {
        *(u16 *) (a0 + 0xe) = *(u32 *) &a2;
        return 1;
    }
    return 0;
}
