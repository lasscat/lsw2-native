/* Converted from lsw2-cpp (func_0206612c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_0206612c(s32 arg0, ds_ptr arg1, s32 arg2) {
    u8 *var_r1;
    u8 *var_r2;

    var_r1 = (arg1 != 0u) ? DS_PTR(u8, arg1) : NULL;
    var_r2 = DS_PTR(u8, DS_ADDR(data_021046fc) + ((u32)arg2 << 6));
    if ((var_r1 != NULL) && (*var_r1 != 0)) {
        do {
            *var_r2 = *var_r1;
            var_r2 += 1;
            var_r1 += 1;
        } while (*var_r1 != 0);
    }
    *var_r2 = 0;
}
