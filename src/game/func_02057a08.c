/* Converted from lsw2-cpp (func_02057a08) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_02057a08(s32 arg0, ds_ptr arg1_va) {
    u8 *arg1 = (arg1_va != 0u) ? DS_PTR(u8, arg1_va) : NULL;
    s8 var_r4;

    if (*arg1 != 0) {
        var_r4 = 1;
    } else {
        var_r4 = 0;
    }
    DS_FIELD_W(s8, game_camera_get(), 0x292, var_r4);
}
