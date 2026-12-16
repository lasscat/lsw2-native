/* Converted from lsw2-cpp (func_0204a5bc) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_0204a5bc(ds_ptr arg0_va, ds_ptr arg1) {
    s16 *arg0 = (arg0_va != 0u) ? DS_PTR(s16, arg0_va) : NULL;
    u8 temp_r4;

    temp_r4 = DS_FIELD_R(u8, arg1, 0xC);
    if (temp_r4 == 4) {
        *arg0 = 0;
        return;
    }
    func_020aae4c(arg0_va, game_camera_get(), temp_r4);
}
