/* Converted from lsw2-cpp (func_0205af6c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_0205af6c(ds_ptr arg0, ds_ptr arg1, ds_ptr arg2_va) {
    u16 *arg2 = (arg2_va != 0u) ? DS_PTR(u16, arg2_va) : NULL;
    void *temp_r0;

    temp_r0 = func_0205afc0(arg1, arg2, DS_FIELD_R(s32, arg1, 4), arg1 + 4);
    if ((temp_r0 == (arg1 + 4)) || ((u32) *arg2 < (u32) DS_FIELD_R(u16, temp_r0, 0xC))) {
        *arg0 = arg1 + 4;
        return;
    }
    *arg0 = temp_r0;
}
