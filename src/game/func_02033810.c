/* Converted from lsw2-cpp (func_02033810) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

s32 func_02033810(ds_ptr arg0) {
    ds_ptr sp_mark;
    ds_ptr vec_va;
    u8 i;
    ds_ptr obj;

    if (DS_FIELD_R(u16, DS_FIELD_R(ds_ptr, arg0, 4), 0xc) != 2u) {
        return 0;
    }
    sp_mark = ds_stack_mark();
    vec_va  = ds_stack_alloc(12u);
    for (i = 0; i < DS_FIELD_R(u8, DS_ADDR(data_021027f8), 0x29); i++) {
        obj = DS_FIELD_R(ds_ptr, DS_ADDR(data_0210930c) + (u32) i * 4u, 0x4c);
        DS_FIELD_W(s32, vec_va, 0, DS_FIELD_R(s32, obj, 0xb0));
        DS_FIELD_W(s32, vec_va, 4, DS_FIELD_R(s32, obj, 0xb4));
        DS_FIELD_W(s32, vec_va, 8, DS_FIELD_R(s32, obj, 0xb8));
        if (func_0200aef8(DS_FIELD_R(ds_ptr, arg0, 4) + 0xb0u, vec_va, 0x1e000) != 0) {
            ds_stack_restore(sp_mark);
            return 1;
        }
    }
    ds_stack_restore(sp_mark);
    return 0;
}
