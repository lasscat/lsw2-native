/* Converted from lsw2-cpp (func_02035720) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_02035720(ds_ptr arg0, s32 arg1) {
    u16 sp0;
    ds_ptr sp8_va;
    ds_ptr sp4_va;
    ds_ptr mark;
    ds_ptr temp_r1;
    ds_ptr temp_r1_2;
    ds_ptr temp_r1_3;

    mark   = ds_stack_mark();
    sp8_va = ds_stack_alloc(4);
    sp4_va = ds_stack_alloc(4);

    func_0205e624(arg0 + 0x54, 0, 8);
    DS_FIELD_W(s8, arg0, 0x30, 5);
    temp_r1 = DS_FIELD_R(ds_ptr, arg0, 4);
    DS_VCALL(temp_r1, 0x3C, s32(*)(ds_ptr, ds_ptr, s32), sp8_va, temp_r1, 6);
    DS_FIELD_W(s32, arg0, 0x10, DS_FIELD_R(s32, sp8_va, 0));
    temp_r1_2 = DS_FIELD_R(ds_ptr, arg0, 4);
    DS_VCALL(temp_r1_2, 0x3C, s32(*)(ds_ptr, ds_ptr, s32), sp4_va, temp_r1_2, 6);
    DS_FIELD_W(s32, arg0, 0x14, DS_FIELD_R(s32, sp4_va, 0));
    DS_FIELD_W(s8, arg0, 0x1D, 1);
    DS_FIELD_W(s32, arg0, 0x54, arg1);
    DS_FIELD_W(s8, arg0, 0x5A, 0);
    DS_FIELD_W(s16, arg0, 0x58, 0x3C);
    sp0 = DS_FIELD_R(u16, arg0, 0x18);
    temp_r1_3 = DS_FIELD_R(ds_ptr, arg0, 4);
    if (DS_FIELD_R(u16, temp_r1_3, 0xCA) != sp0) {
        DS_FIELD_W(u16, temp_r1_3, 0xCA, sp0);
        DS_FIELD_W(s8, temp_r1_3, 0xD0, 1);
    }
    ds_stack_restore(mark);
}
