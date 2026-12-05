/* Converted from lsw2-cpp (func_020293f8) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_020293f8(ds_ptr arg0_va, ds_ptr arg1) {
    s32 *arg0 = (arg0_va != 0u) ? DS_PTR(s32, arg0_va) : NULL;
    ds_ptr temp_r1;

    if (arg1 == 0) {
        *arg0 = 0;
        return;
    }
    temp_r1 = DS_FIELD_R(ds_ptr, arg1, 0x20);
    if (temp_r1 == 0) {
        *arg0 = 0;
        return;
    }
    *arg0 = (s32)(DS_FIELD_R(u32, temp_r1, 0x18) << 1);
}
