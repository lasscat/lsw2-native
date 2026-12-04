/* Converted from lsw2-cpp (func_02018508) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

ds_ptr func_02018508(ds_ptr arg0, s8 arg1) {
    ds_ptr temp_r5;
    ds_ptr var_r0;
    ds_ptr tmp_ptr;
    ds_ptr tmp_ptr2;

    DS_FIELD_W(s16, arg0, 4, 1);
    temp_r5 = DS_ADDR(data_020e5d08) + (u32)((s32)arg1 * 6);
    DS_FIELD_W(s8, arg0, 6, arg1);
    DS_FIELD_W(s8, arg0, 7, 0);
    DS_FIELD_W(s8, arg0, 8, 0);
    var_r0 = func_0205e80c(0x3A0u, 3u, 4);
    if (var_r0 != 0u) {
        var_r0 = func_020bbfe8(var_r0);
    }
    DS_FIELD_W(ds_ptr, arg0, 0, var_r0);
    tmp_ptr = func_0205ab1c(DS_FIELD_R(u16, temp_r5, 2));
    func_020bbeb0(DS_FIELD_R(ds_ptr, arg0, 0), tmp_ptr);
    tmp_ptr2 = func_0205ab58(DS_FIELD_R(u16, temp_r5, 4));
    func_020bbf78(DS_FIELD_R(ds_ptr, arg0, 0), (s32)DS_FIELD_R(u16, temp_r5, 4), (s32)tmp_ptr2, 1);
    DS_FIELD_W(s8, DS_FIELD_R(ds_ptr, arg0, 0), 0x39C, 0);
    DS_VCALL(DS_ADDR(data_02101ae4), 0x8u, void (*)(ds_ptr, ds_ptr), DS_ADDR(data_02101ae4), arg0);
    return arg0;
}
