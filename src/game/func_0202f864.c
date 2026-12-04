/* Converted from lsw2-cpp (func_0202f864) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

ds_ptr func_0202f864(ds_ptr arg0, s32 arg1, s32 arg2, s32 arg3) {
    ds_ptr sp_mark = ds_stack_mark();
    ds_ptr sp0_va  = ds_stack_alloc(4u);
    ds_ptr temp_r1;

    func_0202d900(arg0, arg1, (s8) arg2);
    DS_FIELD_W(ds_ptr, arg0, 0, DS_ADDR(data_020fdd84));
    DS_FIELD_W(s32, arg0, 0x10, 0);
    DS_FIELD_W(s32, arg0, 0x14, 0);
    DS_FIELD_W(s16, arg0, 0x18, 0);
    DS_FIELD_W(s16, arg0, 0x1A, 0);
    DS_FIELD_W(s8, arg0, 0x1C, 1);
    DS_FIELD_W(s8, arg0, 0x1D, 1);
    DS_FIELD_W(s8, arg0, 0x1E, 0);
    DS_FIELD_W(s8, arg0, 0x1F, 0);
    DS_FIELD_W(s8, arg0, 0x20, 0);
    DS_FIELD_W(s32, arg0, 0x24, 0);
    DS_FIELD_W(s32, arg0, 0x28, 0);
    DS_FIELD_W(s32, arg0, 0x2C, 0);
    temp_r1 = DS_FIELD_R(ds_ptr, arg0, 4);
    DS_VCALL(temp_r1, 0x3cu, void (*)(ds_ptr, ds_ptr, s32), sp0_va, temp_r1, 6);
    DS_FIELD_W(s32, arg0, 0x14, DS_FIELD_R(s32, sp0_va, 0));
    if (arg3 != 0) {
        DS_FIELD_W(ds_ptr, arg0, 0x24, func_02018420(DS_ADDR(data_02101ae4), 1));
        DS_FIELD_W(ds_ptr, arg0, 0x28, func_02018420(DS_ADDR(data_02101ae4), 2));
    }
    ds_stack_restore(sp_mark);
    return arg0;
}
