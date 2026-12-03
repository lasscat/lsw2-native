/* Converted from lsw2-cpp (func_02034bd0) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_02034bd0(ds_ptr arg0, s8 arg1) {
    s32 sp8;
    s32 sp4;
    u16 sp0;
    void *temp_r1;
    void *temp_r1_2;
    void *temp_r1_3;

    func_0205e624(arg0 + 0x54, 0, 1);
    DS_FIELD_W(s8, arg0, 0x30, 1);
    temp_r1                     = DS_FIELD_R(ds_ptr, arg0, 4);
    DS_VCALL(temp_r1, 0x3C, s32(*)(ds_ptr, ds_ptr, s32), &sp8, temp_r1, 6);
    DS_FIELD_W(s32, arg0, 0x10, sp8);
    temp_r1_2                    = DS_FIELD_R(ds_ptr, arg0, 4);
    DS_VCALL(temp_r1_2, 0x3C, s32(*)(ds_ptr, ds_ptr, s32), &sp4, temp_r1_2, 6);
    DS_FIELD_W(s32, arg0, 0x14, sp4);
    DS_FIELD_W(s8, arg0, 0x1D, 1);
    DS_FIELD_W(s8, arg0, 0x54, arg1);
    DS_FIELD_W(u16, &sp0, 0, DS_FIELD_R(u16, arg0, 0x18));
    temp_r1_3                    = DS_FIELD_R(ds_ptr, arg0, 4);
    if (DS_FIELD_R(u16, temp_r1_3, 0xCA) != sp0) {
        DS_FIELD_W(u16, temp_r1_3, 0xCA, sp0);
        DS_FIELD_W(s8, temp_r1_3, 0xD0, 1);
    }
}
