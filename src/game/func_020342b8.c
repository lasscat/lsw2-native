/* Converted from lsw2-cpp (func_020342b8) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

ds_ptr func_020342b8(ds_ptr arg0) {
    ds_ptr temp_r2;
    ds_ptr temp_r0;

    DS_FIELD_W(ds_ptr, arg0, 0, DS_ADDR(data_020fdf10));
    temp_r2 = DS_FIELD_R(ds_ptr, arg0, 0x4C);
    if (temp_r2 != 0u) {
        DS_FIELD_R(u32, temp_r2, 8) |= 2u;
        DS_FIELD_W(ds_ptr, arg0, 0x4C, 0u);
    }
    temp_r0 = DS_FIELD_R(ds_ptr, arg0, 0x50);
    if (temp_r0 != 0u) {
        func_020b973c(temp_r0);
        DS_FIELD_W(ds_ptr, arg0, 0x50, 0u);
    }
    func_0202f9f4(arg0);
    func_0205e84c((s32)arg0);
    return arg0;
}
