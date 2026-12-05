/* Converted from lsw2-cpp (func_020ab40c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

s32 func_020ab40c(s32 arg0, u16 arg1) {
    ds_ptr sp0_va;
    ds_ptr sp4_va;
    ds_ptr r4;
    ds_ptr r7;
    ds_ptr mark;

    if (arg1 == 0xffff) {
        return 0;
    }
    DS_FIELD_W(u16, arg0, 0x12, arg1);
    r7 = DS_GLOBAL(ds_ptr, data_021027f4);

    /* ARM frame: sp+0 is the u16 input, sp+4 is the word output of func_0205af6c. */
    mark   = ds_stack_mark();
    sp0_va = ds_stack_alloc(4u);
    sp4_va = ds_stack_alloc(4u);
    DS_FIELD_W(u16, sp0_va, 0, arg1);
    func_0205af6c(sp4_va, r7, sp0_va);
    r4 = DS_FIELD_R(ds_ptr, sp4_va, 0);

    if (r4 == r7 + 4u) {
        r4 = 0u;
    } else {
        func_0205b1e0((s32) r7, DS_FIELD_R(s32, r4, 0x10), 1);
        r4 = DS_FIELD_R(ds_ptr, DS_FIELD_R(ds_ptr, r4, 0x10), 0);
    }

    if (r4 == 0u) {
        ds_ptr base;
        u16 off;
        u16 type;

        r4   = func_0205ab30(arg1);
        off  = DS_FIELD_R(u16, r4, 0xc);
        type = DS_FIELD_R(u16, r4, 0xe);
        base = (ds_ptr) ((u32) r4 + (u32) off);
        if (type == 1) {
            if (DS_FIELD_R(u32, r4, 0) == 0x30585442u) {
                base = (ds_ptr) ((u32) r4 + DS_FIELD_R(u32, base, 0));
            } else {
                base = 0u;
            }
        } else {
            base = (ds_ptr) ((u32) r4 + DS_FIELD_R(u32, (u32) base + 4u, 0));
        }
        func_020ab8e4(arg0, (s32) r4, base);
    }

    {
        ds_ptr base;
        u16 off  = DS_FIELD_R(u16, r4, 0xc);
        u16 type = DS_FIELD_R(u16, r4, 0xe);

        base = (ds_ptr) ((u32) r4 + (u32) off);
        if (type == 1) {
            if (DS_FIELD_R(u32, r4, 0) == 0x30585442u) {
                base = (ds_ptr) ((u32) r4 + DS_FIELD_R(u32, base, 0));
            } else {
                base = 0u;
            }
        } else {
            base = (ds_ptr) ((u32) r4 + DS_FIELD_R(u32, (u32) base + 4u, 0));
        }
        DS_FIELD_W(u32, arg0, 0xc, base);
    }

    DS_FIELD_W(u16, arg0, 0x14, (u16) (DS_FIELD_R(u16, arg0, 0x14) | 4u));
    {
        ds_ptr p = DS_FIELD_R(ds_ptr, arg0, 4);
        ds_ptr q = (ds_ptr) ((u32) p + DS_FIELD_R(u16, p, 0xe));
        func_020c61e0((s32) ((u32) p + DS_FIELD_R(u32, q, 0xc)), 0, 0x40);
    }
    {
        ds_ptr p = DS_FIELD_R(ds_ptr, arg0, 4);
        ds_ptr q = (ds_ptr) ((u32) p + DS_FIELD_R(u16, p, 0xe));
        func_020c61e0((s32) ((u32) p + DS_FIELD_R(u32, q, 0xc)), 0, 0x80);
    }

    ds_stack_restore(mark);
    return 1;
}
