/* Converted from lsw2-cpp (func_0205af6c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_0205af6c(ds_ptr arg0, ds_ptr arg1, ds_ptr arg2_va) {
    ds_ptr temp_r0;

    temp_r0 = func_0205afc0(arg1, arg2_va, DS_FIELD_R(s32, arg1, 4), (u32)arg1 + 4);
    if ((temp_r0 == (u32)arg1 + 4) ||
        ((u32)DS_FIELD_R(u16, arg2_va, 0) < (u32)DS_FIELD_R(u16, temp_r0, 0xC))) {
        DS_FIELD_W(ds_ptr, arg0, 0, (u32)arg1 + 4);
        return;
    }
    DS_FIELD_W(ds_ptr, arg0, 0, temp_r0);
}
