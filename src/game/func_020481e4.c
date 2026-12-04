/* Converted from lsw2-cpp (func_020481e4) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

ds_ptr func_020481e4(ds_ptr arg0) {
    ds_ptr temp_r0;
    ds_ptr temp_r2;

    DS_FIELD_W(ds_ptr, arg0, 0, DS_ADDR(data_020fe3a8));
    temp_r0 = DS_FIELD_R(ds_ptr, arg0, 0x24);
    if (temp_r0 != 0u) {
        func_020b973c(temp_r0);
        DS_FIELD_W(ds_ptr, arg0, 0x24, 0u);
    }
    temp_r2 = DS_FIELD_R(ds_ptr, arg0, 0x20);
    if (temp_r2 != 0u) {
        DS_FIELD_R(u32, temp_r2, 0x384) |= 0x80000000u;
        DS_FIELD_W(ds_ptr, arg0, 0x20, 0u);
    }
    return arg0;
}
