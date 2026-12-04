/* Converted from lsw2-cpp (func_020b9584) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

ds_ptr func_020b9584(u16 arg0, ds_ptr arg1) {
    ds_ptr temp_r0;

    temp_r0 = func_0205e80c(0x1C, 3, 4);
    if (temp_r0 == 0u) {
        return 0u;
    }
    return func_020b95f4(temp_r0, arg1, arg0, 0u);
}
