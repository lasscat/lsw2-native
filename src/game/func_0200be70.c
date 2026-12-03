/* Converted from lsw2-cpp (func_0200be70) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_0200be70(ds_ptr arg0) {
    s32 sp0[3];
    s32 temp_r0;
    s32 temp_r5;
    s32 temp_r6;
    void *temp_r0_2;
    void *temp_r1;
    ds_ptr temp_r2;

    DS_FIELD_W(ds_ptr, arg0, 0x1C8, func_020082a4(arg0 + 0x10, 5, 1));
    temp_r6                         = FX_Div(DS_FIELD_R(s32, arg0, 0x1C4), 0x2000);
    temp_r5                         = FX_Div(DS_FIELD_R(s32, arg0, 0x1C0), 0x2000);
    temp_r0                         = FX_Div(DS_FIELD_R(s32, arg0, 0x1BC), 0x2000);
    sp0[1]                          = temp_r5;
    sp0[2]                          = temp_r6;
    sp0[0]                          = temp_r0;
    func_0204c594(DS_FIELD_R(ds_ptr, arg0, 0x1C8), sp0);
    temp_r0_2 = DS_FIELD_R(ds_ptr, arg0, 0x1C8);
    temp_r2   = arg0 + 0xB0;
    temp_r1   = temp_r0_2 + 4;
    if (temp_r1 != temp_r2) {
        DS_FIELD_W(s32, temp_r1, 0, (s32) DS_FIELD_R(s32, temp_r2, 0));
        DS_FIELD_W(s32, temp_r1, 4, (s32) DS_FIELD_R(s32, temp_r2, 4));
        DS_FIELD_W(s32, temp_r1, 8, (s32) DS_FIELD_R(s32, temp_r2, 8));
    }
    func_02008288(arg0 + 0x10, 1, 1);
    func_02001990(arg0, 1);
    DS_FIELD_W(s32, arg0, 0x84, 0x11);
    DS_FIELD_W(ds_ptr, arg0, 0x18, DS_ADDR(func_0200bfc0));
}
