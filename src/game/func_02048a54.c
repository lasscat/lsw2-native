/* Converted from lsw2-cpp (func_02048a54) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_02048a54(ds_ptr arg0, s32 arg1) {
    s32 var_r0;
    s32 v;
    ds_ptr sp_mark;
    ds_ptr sp0_va;

    DS_FIELD_W(u8, arg0, 0x30, (u8) arg1);
    v = arg1 & 0xFF;
    if (v != 1) {
        return;
    }
    sp_mark = ds_stack_mark();
    sp0_va  = ds_stack_alloc(4u);
    func_0204a5bc(sp0_va, DS_FIELD_R(ds_ptr, arg0, 4) + 0x5CE);
    var_r0 = (s32) (s16) (u16) (DS_FIELD_R(u16, DS_FIELD_R(ds_ptr, arg0, 4), 0xCA) - DS_PTR(u16, sp0_va)[0]);
    if (var_r0 < 0) {
        var_r0 = 0 - var_r0;
    }
    if (var_r0 < 0x4000) {
        DS_FIELD_W(s8, arg0, 0x1C, 0);
        ds_stack_restore(sp_mark);
        return;
    }
    DS_FIELD_W(s8, arg0, 0x1C, 1);
    ds_stack_restore(sp_mark);
}
