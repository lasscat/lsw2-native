/* Converted from lsw2-cpp (func_0205e0a0) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_0205e0a0(ds_ptr arg0) {
    s32 var_r0;
    u16 var_r5;

    var_r5 = DS_FIELD_R(u16, arg0, 0x1C);
    if (var_r5 == 0) {
        var_r5 = (u16) DS_FIELD_R(u8, arg0, 0x21);
    }
    var_r0 = func_0205e818(var_r5 * 0xC, DS_FIELD_R(u8, arg0, 0x20), 4);
    if (var_r0 != 0) {
        var_r0 = func_020e4600(var_r0, var_r5, 0xC, 0, DS_ADDR(func_0205e130), 0);
    }
    DS_FIELD_W(s32, (arg0 + (DS_FIELD_R(u8, arg0, 0x22) * 4)), 4, var_r0);
    func_0205e144(arg0, DS_FIELD_R(u8, arg0, 0x22), var_r5);
    DS_FIELD_W(u16, arg0, 0x1C, (u16) (DS_FIELD_R(u16, arg0, 0x1C) + var_r5));
    DS_FIELD_W(u8, arg0, 0x22, (u8) (DS_FIELD_R(u8, arg0, 0x22) + 1));
}
