/* Converted from lsw2-cpp (func_02022368) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

ds_ptr func_02022368(ds_ptr arg0) {
    ds_ptr temp_r2;

    DS_FIELD_W(ds_ptr, arg0, 0, DS_ADDR(data_020fd7a8));
    temp_r2                        = DS_FIELD_R(ds_ptr, arg0, 0x230);
    DS_FIELD_W(s32, temp_r2, 8, (s32) (DS_FIELD_R(s32, temp_r2, 8) | 2));
    func_020120ac(arg0);
    func_0205e84c(arg0);
    return arg0;
}
