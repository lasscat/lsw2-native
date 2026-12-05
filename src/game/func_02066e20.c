/* Converted from lsw2-cpp (func_02066e20) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_02066e20(ds_ptr arg0, ds_ptr arg1) {
    ds_ptr var_r0;
    u32 i;

    if (DS_FIELD_R(u16, arg0, 0xC16) == 0) {
        return;
    }
    var_r0 = DS_FIELD_R(ds_ptr, arg0, 0xC);
    if (var_r0 != 0) {
        var_r0 = func_020e4600(var_r0, DS_FIELD_R(u16, arg0, 0xC16), 4, 0, DS_ADDR(func_02066ec4), 0);
    }
    DS_FIELD_W(ds_ptr, arg0, 0, var_r0);
    DS_FIELD_W(ds_ptr, arg0, 0xC, DS_FIELD_R(ds_ptr, arg0, 0xC) + (DS_FIELD_R(u16, arg0, 0xC16) * 4 + 8));
    for (i = 0; i < DS_FIELD_R(u16, arg0, 0xC16); i++) {
        DS_FIELD_W(ds_ptr, DS_FIELD_R(ds_ptr, arg0, 0), i << 2, arg1);
        arg1                                       = arg1 + 0x10;
    }
}
