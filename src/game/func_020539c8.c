/* Converted from lsw2-cpp (func_020539c8) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

s32 func_020539c8(ds_ptr arg0_va) {
    s32 *arg0 = (arg0_va != 0u) ? DS_PTR(s32, arg0_va) : NULL;
    s32 t = *(s32 *) (DS_ADDR(data_02101b78) + arg0[0] * 32 + 4) & 7;
    if (t == 1 && arg0[1] >= 3) {
        goto ret1;
    }
    if (t == 2 && arg0[1] >= 2) {
        goto ret1;
    }
    if (t == 4 && arg0[1] == 2) {
        goto ret1;
    }
    goto ret0;
ret1:
    return 1;
ret0:
    return 0;
}
