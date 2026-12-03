/* Converted from lsw2-cpp (func_02001a78) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

ds_ptr func_02001a78(ds_ptr arg0, s32 arg1, s32 arg2) {
    ds_ptr sp_mark = ds_stack_mark();
    ds_ptr sp4 = ds_stack_alloc(0x48u);

    DS_FIELD_W(s32, sp4, 0x24, 0);
    DS_FIELD_W(s32, sp4, 0x28, 0);
    DS_FIELD_W(s32, sp4, 0x2C, 0);
    DS_FIELD_W(s32, sp4, 0x30, 0x1000);
    DS_FIELD_W(s32, sp4, 0x34, 0x1000);
    DS_FIELD_W(s32, sp4, 0x38, 0x1000);
    DS_FIELD_W(u16, sp4, 0x3C, 0);
    DS_FIELD_W(u16, sp4, 0x3E, 0);
    DS_FIELD_W(u16, sp4, 0x40, 0);
    DS_FIELD_W(s8, sp4, 0x44, 1);
    DS_FIELD_W(s8, sp4, 0x45, 1);
    func_0200fe94(arg0, 0x4000, arg1, arg2, sp4);
    DS_FIELD_W(ds_ptr, arg0, 0, DS_ADDR(data_020fcc88));
    DS_FIELD_W(s32, arg0, 0x1BC, 0);
    DS_FIELD_W(s32, arg0, 0x1C0, 0);
    DS_FIELD_W(s32, arg0, 0x1C4, 0);
    DS_FIELD_W(s32, arg0, 0x1C8, 0);
    DS_FIELD_W(s32, arg0, 0x1CC, 0);
    DS_FIELD_W(s32, arg0, 0x1D0, 0);
    ds_stack_restore(sp_mark);
    return arg0;
}
