/* Converted from lsw2-cpp (func_02069db8) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

ds_ptr func_02069db8(ds_ptr arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    s32 var_r0;
    s32 var_r0_2;

    DS_FIELD_W(ds_ptr, arg0, 0, DS_ADDR(data_020fe6d0));
    DS_FIELD_W(s32, arg0, 4, arg1);
    DS_FIELD_W(s32, arg0, 8, arg2);
    DS_FIELD_W(s32, arg0, 0xC, arg3);
    DS_FIELD_W(s32, arg0, 0x10, arg4);
    DS_FIELD_W(s32, arg0, 0x14, 0);
    DS_FIELD_W(s32, arg0, 0x18, 0);
    DS_FIELD_W(s32, arg0, 0x1C, 0);
    DS_FIELD_W(s32, arg0, 0x20, 0);
    DS_FIELD_W(s32, arg0, 0x24, 0);
    DS_FIELD_W(ds_ptr, arg0, 0, DS_ADDR(data_020fe7fc));
    DS_FIELD_W(s32, arg0, 0x28, 0);
    DS_FIELD_W(s32, arg0, 0x2C, 0);
    DS_FIELD_W(s32, arg0, 0x30, (s32) DS_GLOBAL(s32, data_020ff9a4));
    DS_FIELD_W(s32, arg0, 0x34, 0);
    func_020534e0(arg0 + 0x38);
    func_020534e0(arg0 + 0x40);
    func_020534e0(arg0 + 0x48);
    func_0206549c(arg0 + 0x50);
    DS_FIELD_W(s8, arg0, 0x80, 0);
    DS_FIELD_W(s8, arg0, 0x81, 0);
    DS_FIELD_W(s16, arg0, 0x84, 0);
    DS_FIELD_W(s16, arg0, 0x86, 0);
    DS_FIELD_W(s32, arg0, 0x88, 0);
    DS_FIELD_W(s32, arg0, 0x8C, 0);
    var_r0                       = func_0205e80c(0x2C, 3, 4);
    if (var_r0 != 0) {
        var_r0 = func_0206d4d0(var_r0, 0, 1, 2, 3);
    }
    DS_FIELD_W(s32, arg0, 0x88, var_r0);
    var_r0_2                     = func_0205e80c(0x2C, 3, 4);
    if (var_r0_2 != 0) {
        var_r0_2 = func_0206d4d0(var_r0_2, 1, 1, 0, 1);
    }
    DS_FIELD_W(s32, arg0, 0x8C, var_r0_2);
    return arg0;
}
