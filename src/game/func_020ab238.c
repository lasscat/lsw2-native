/* Converted from lsw2-cpp (func_020ab238) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

s32 func_020ab238(s32 arg0, s16 arg1) {
    ds_ptr mark;
    ds_ptr frame;
    ds_ptr sp0_va;
    ds_ptr sp4_va;
    ds_ptr sp8_va;
    ds_ptr r7;
    ds_ptr r4;
    ds_ptr r8;
    ds_ptr p;
    s32 v;

    /* ARM frame: sp+0 (halfword arg), +4 (word result), +8 (u16 sp8[5]). */
    mark = ds_stack_mark();
    frame = ds_stack_alloc(0x14);
    sp0_va = frame;
    sp4_va = frame + 4;
    sp8_va = frame + 8;

    DS_FIELD_W(u16, sp0_va, 0, (u16)arg1);
    r7 = DS_GLOBAL(ds_ptr, data_021027f4);
    func_0205af6c(sp4_va, r7, sp0_va);
    r4 = DS_FIELD_R(ds_ptr, sp4_va, 0);
    if (r4 == r7 + 4) {
        r4 = 0;
    } else {
        func_0205b1e0((s32)r7, DS_FIELD_R(s32, r4, 0x10), 1);
        r4 = DS_FIELD_R(ds_ptr, DS_FIELD_R(ds_ptr, r4, 0x10), 0);
    }
    if (r4 == 0) {
        r4 = func_0205ab30(arg1);
        DC_FlushRange(r4, (u32)(func_020c293c(r4) + 0x20));
        p = r4 + (u32)DS_FIELD_R(u16, r4, 0xc);
        if (DS_FIELD_R(u16, r4, 0xe) == 1) {
            r8 = (DS_FIELD_R(u32, r4, 0) == 0x30585442u) ? r4 + DS_FIELD_R(u32, p, 0) : 0;
        } else {
            r8 = r4 + DS_FIELD_R(u32, p, 4);
        }
        func_0201c778(sp8_va);
        r7 = func_020abe14(DS_ADDR(data_0210a0b4), r8, (s32)sp8_va);
        func_02064f7c(r7);
        func_0205b41c((s32)DS_GLOBAL(ds_ptr, data_021027f4), arg1, (s32)r7);
        if (func_020ab900(arg0, (s32)r8, (s32)r7) != 0) {
            func_020ab8e4(arg0, (s32)r4, r8);
        }
    }
    p = r4 + (u32)DS_FIELD_R(u16, r4, 0xc);
    if (DS_FIELD_R(u16, r4, 0xe) == 1) {
        r4 = (DS_FIELD_R(u32, r4, 0) == 0x30585442u) ? r4 + DS_FIELD_R(u32, p, 0) : 0;
    } else {
        r4 = r4 + DS_FIELD_R(u32, p, 4);
    }
    v = func_0205b454((s32)DS_GLOBAL(ds_ptr, data_021027f4), arg1);
    DS_FIELD_W(s32, arg0, 8, v);
    func_02064f90(v);
    DS_FIELD_W(u16, arg0, 0x14, (u16)(DS_FIELD_R(u16, arg0, 0x14) | 4u));
    func_020c4070(DS_FIELD_R(s32, arg0, 4), (s32)r4);
    {
        ds_ptr q = DS_FIELD_R(ds_ptr, arg0, 4);
        ds_ptr w = q + (u32)DS_FIELD_R(u16, q, 0xe);
        func_020c61e0((s32)(q + DS_FIELD_R(u32, w, 0xc)), 0, 0x40);
    }
    {
        ds_ptr q = DS_FIELD_R(ds_ptr, arg0, 4);
        ds_ptr w = q + (u32)DS_FIELD_R(u16, q, 0xe);
        func_020c61e0((s32)(q + DS_FIELD_R(u32, w, 0xc)), 0, 0x80);
    }
    ds_stack_restore(mark);
    return 1;
}
