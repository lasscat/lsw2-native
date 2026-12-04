/* Converted from lsw2-cpp (func_020abc9c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

ds_ptr func_020abc9c(ds_ptr arg0, ds_ptr arg1, s32 arg2) {
    s32 var_r4;

    func_02064f48(arg0);
    func_0201c7a0(arg0 + 0x14, arg2);
    DS_FIELD_W(s32, arg0, 0x10, func_0201c828(arg0 + 0x14));
    if (DS_FIELD_R(u16, arg1, 0x10) & 1) {
        var_r4 = 1;
    } else {
        var_r4 = 0;
    }
    if (var_r4 != 0) {
        DS_FIELD_W(u16, arg1, 0x10, (u16) (DS_FIELD_R(u16, arg1, 0x10) & ~1));
        DS_FIELD_W(u16, arg1, 0x20, (u16) (DS_FIELD_R(u16, arg1, 0x20) & ~1));
        DS_FIELD_W(u16, arg1, 0x32, (u16) (DS_FIELD_R(u16, arg1, 0x32) & ~1));
    }
    func_02064ff0(arg0, arg1);
    if (var_r4 != 0) {
        DS_FIELD_W(u16, arg1, 0x10, (u16) (DS_FIELD_R(u16, arg1, 0x10) | 1));
        DS_FIELD_W(u16, arg1, 0x20, (u16) (DS_FIELD_R(u16, arg1, 0x20) | 1));
        DS_FIELD_W(u16, arg1, 0x32, (u16) (DS_FIELD_R(u16, arg1, 0x32) | 1));
    }
    DS_FIELD_W(u16, arg0, 0x14, (u16) (DS_FIELD_R(u16, arg0, 0x14) | 0x20));
    return arg0;
}
