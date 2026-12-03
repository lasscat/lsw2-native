/* Converted from lsw2-cpp (func_020655d8) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_020655d8(ds_ptr arg0_va) {
    u32 *arg0 = (arg0_va != 0u) ? DS_PTR(u32, arg0_va) : NULL;
    u32 temp_r0;

    temp_r0 = *arg0;
    if (temp_r0 >= 5U) {
        return;
    }
    func_0206556c(temp_r0, 0);
    *arg0 = 5;
}
