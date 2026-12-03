/* Converted from lsw2-cpp (func_020101e8) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_020101e8(ds_ptr arg0, s32 arg1, s32 arg2) {
    u8 sp0[12];
    s32 temp_r0_2;
    s32 temp_r9;
    s32 var_r4;
    u16 temp_r0;
    u16 temp_r5;

    if (arg1 == DS_FIELD_R(u16, arg0, 0x180)) {
        return;
    }
    temp_r5 = DS_FIELD_R(u16, arg0, 0xEA);
    func_0201c778(sp0);
    var_r4 = 0;
    if (arg2 != 0) {
        func_0201c7e8(sp0, DS_FIELD_R(s32, arg0, 0xE0) + 0x14);
        var_r4 = func_0201c9e8(sp0);
        if (var_r4 != 0) {
            func_02064f90(DS_FIELD_R(s32, arg0, 0xE0));
        }
    }
    temp_r0 = DS_FIELD_R(u16, arg0, 0x1A8);
    if (temp_r0 & 1) {
        DS_FIELD_W(u16, arg0, 0x1A8, (u16) (temp_r0 & ~1));
        func_0209f590(arg0 + 0xD4);
        func_0205ccd4(arg0 + 0x2C);
        temp_r0_2 = DS_FIELD_R(s32, arg0, 0x190);
        if (temp_r0_2 != 0) {
            func_0205c8b0(temp_r0_2, arg0);
            temp_r9 = DS_FIELD_R(s32, arg0, 0x190);
            if (temp_r9 != 0) {
                func_0205c368(temp_r9);
                func_0205e84c(temp_r9);
            }
            DS_FIELD_W(s32, arg0, 0x190, 0);
        }
    }
    func_020100ec(arg0, (s32 *) (DS_ADDR(data_020eb7b8) + (arg1 * 8)), arg1);
    if (arg2 == 0) {
        return;
    }
    if (temp_r5 != 0xFFFF) {
        func_020ab40c(arg0 + 0xD8, temp_r5);
    } else {
        func_020ab40c(arg0 + 0xD8, func_0201ca1c(DS_FIELD_R(u16, arg0, 0x180)));
    }
    if (var_r4 == 0) {
        return;
    }
    func_020ab574(arg0 + 0xD8, sp0, 1);
    func_02064f7c(DS_FIELD_R(s32, arg0, 0xE0));
}
