/* Converted from lsw2-cpp (func_0208c6dc) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

s32 func_0208c6dc(ds_ptr arg0_va, u32 arg1) {
    s32 *arg0 = (arg0_va != 0u) ? DS_PTR(s32, arg0_va) : NULL;
    u32 i;
    s32 t;
    if (arg1 >= 0x10) {
        return 0;
    }
    t = arg1 * 0xb;
    for (i = 0; i < 0xa; i++) {
        if ((arg0[t >> 5] & (1 << (t & 0x1f))) == 0) {
            return 0;
        }
        t++;
    }
    return 1;
}
