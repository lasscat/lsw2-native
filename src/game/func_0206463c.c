/* Converted from lsw2-cpp (func_0206463c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

u32 game_touch_start_auto_sampling(ds_ptr arg0_va) {
    u8 *arg0 = (arg0_va != 0u) ? DS_PTR(u8, arg0_va) : NULL;
    u32 temp_r0;
    u32 var_r0;

    temp_r0 = (u32) (*arg0 << 0x1E) >> 0x1F;
    if (temp_r0 != 0) {
        return temp_r0;
    }
    TP_RequestAutoSamplingStartAsync(0x20, 4, arg0_va + 2, 5);
    TP_WaitBusy(2);
    var_r0 = func_020d39f4(2);
    if (var_r0 == 0) {
        var_r0 = *arg0 | 2;
        *arg0  = (u8) var_r0;
    }
    return var_r0;
}
