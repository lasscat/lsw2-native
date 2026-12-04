/* Converted from lsw2-cpp (func_02048238) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

ds_ptr func_02048238(ds_ptr arg0) {
    ds_ptr f24;
    ds_ptr temp_r2;

    DS_FIELD_W(ds_ptr, arg0, 0u, DS_ADDR(data_020fe3a8));
    f24 = DS_FIELD_R(ds_ptr, arg0, 0x24u);
    if (f24 != 0u) {
        func_020b973c(f24);
        DS_FIELD_W(ds_ptr, arg0, 0x24u, 0u);
    }
    temp_r2 = DS_FIELD_R(ds_ptr, arg0, 0x20u);
    if (temp_r2 != 0u) {
        DS_FIELD_W(u32, temp_r2, 0x384u, DS_FIELD_R(u32, temp_r2, 0x384u) | 0x80000000u);
        DS_FIELD_W(ds_ptr, arg0, 0x20u, 0u);
    }
    func_0205e84c((s32)arg0);
    return arg0;
}
