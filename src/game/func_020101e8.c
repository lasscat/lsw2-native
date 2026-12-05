/* Converted from lsw2-cpp (func_020101e8) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_020101e8(ds_ptr arg0, s32 arg1, s32 arg2) {
    u16 temp_r5;
    s32 var_r4;
    u16 field;
    ds_ptr sp0_va;
    ds_ptr mark;

    if (arg1 == (s32)DS_FIELD_R(u16, arg0, 0x180)) {
        return;
    }
    temp_r5 = DS_FIELD_R(u16, arg0, 0xEA);

    /* sp0 is sp+0x0 in ARM: a 12-byte local passed to several calls as a DS address. */
    mark = ds_stack_mark();
    sp0_va = ds_stack_alloc(12u);
    func_0201c778(sp0_va);
    var_r4 = 0;
    if (arg2 != 0) {
        func_0201c7e8(sp0_va, (ds_ptr)((u32)DS_FIELD_R(s32, arg0, 0xE0) + 0x14u));
        var_r4 = (s32)func_0201c9e8(sp0_va);
        if (var_r4 != 0) {
            func_02064f90((ds_ptr)DS_FIELD_R(s32, arg0, 0xE0));
        }
    }

    field = DS_FIELD_R(u16, arg0, 0x1A8);
    if (field & 1u) {
        DS_FIELD_W(u16, arg0, 0x1A8, (u16)(field & ~1u));
        func_0209f590(arg0 + 0xD4);
        func_0205ccd4(arg0 + 0x2c);
        {
            s32 temp_r0_2 = DS_FIELD_R(s32, arg0, 0x190);
            if (temp_r0_2 != 0) {
                func_0205c8b0(temp_r0_2, (s32)arg0);
                {
                    s32 temp_r9 = DS_FIELD_R(s32, arg0, 0x190);
                    if (temp_r9 != 0) {
                        func_0205c368(temp_r9);
                        func_0205e84c(temp_r9);
                    }
                }
                DS_FIELD_W(s32, arg0, 0x190, 0);
            }
        }
    }

    func_020100ec(arg0, (ds_ptr)((u32)DS_ADDR(data_020eb7b8) + ((u32)arg1 << 3)), arg1);
    if (arg2 == 0) {
        ds_stack_restore(mark);
        return;
    }
    if (temp_r5 != 0xFFFFu) {
        func_020ab40c((s32)(arg0 + 0xD8), temp_r5);
    } else {
        func_020ab40c((s32)(arg0 + 0xD8), func_0201ca1c(DS_FIELD_R(u16, arg0, 0x180)));
    }
    if (var_r4 == 0) {
        ds_stack_restore(mark);
        return;
    }
    func_020ab574(arg0 + 0xD8, (s32)sp0_va, 1);
    func_02064f7c((ds_ptr)DS_FIELD_R(s32, arg0, 0xE0));
    ds_stack_restore(mark);
}
