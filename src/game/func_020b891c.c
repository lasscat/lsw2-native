/* Converted from lsw2-cpp (func_020b891c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_020b891c(u32 ch, u32 idx) {
    ds_ptr obj_va;
    ds_ptr rec_va;
    ds_ptr voice_va;
    ds_ptr desc_va;
    ds_ptr state_va;
    ds_ptr table_va;
    ds_ptr flags_va;
    s32 lo = -1;
    s32 hi = 0;
    u8 rflags;
    u8 dflags2;
    u8 cur;
    u16 val;

    if (ch == 0xffu) {
        return;
    }

    obj_va   = DS_FIELD_R(ds_ptr, DS_ADDR(data_0210daf0), 0);
    rec_va   = (u32)(obj_va + 0x4bcu) + (u32)(ch * 32u);
    voice_va = (u32)DS_FIELD_R(ds_ptr, obj_va, 4) +
               (u32)((u32)DS_FIELD_R(u8, rec_va, 5) * 32u);
    rflags   = DS_FIELD_R(u8, rec_va, 0xb);
    desc_va  = DS_FIELD_R(ds_ptr, (u32)(voice_va + (u32)(idx * 4u)), 0x14);
    state_va = (u32)(rec_va + 0x14u) + (u32)(idx * 4u);
    dflags2  = DS_FIELD_R(u8, desc_va, 8);

    if ((rflags & 2u) == 0u) {
        if ((dflags2 & 4u) != 0u) {
            lo = DS_FIELD_R(u8, desc_va, 0xc);
            hi = DS_FIELD_R(u8, desc_va, 0xd);
        } else if ((dflags2 & 2u) != 0u) {
            lo = DS_FIELD_R(u8, desc_va, 0xa);
            hi = DS_FIELD_R(u8, desc_va, 0xb);
        }
    } else if ((dflags2 & 2u) != 0u) {
        lo = DS_FIELD_R(u8, desc_va, 0xa);
        hi = DS_FIELD_R(u8, desc_va, 0xb);
    }

    table_va = DS_FIELD_R(ds_ptr, desc_va, 0);
    cur = DS_FIELD_R(u8, state_va, 2);
    if (lo == hi && cur == (u8)lo) {
        DS_FIELD_W(u8, state_va, 2, (u8)lo);
        DS_FIELD_W(u16, state_va, 0, DS_FIELD_R(u16, table_va, (u32)(lo * 2)));
        return;
    }

    val = (u16)(DS_FIELD_R(u16, state_va, 0) + 1u);
    DS_FIELD_W(u16, state_va, 0, val);
    if (val < DS_FIELD_R(u16, table_va, (u32)((u32)cur + 1u) * 2u)) {
        return;
    }
    cur = (u8)(cur + 1u);
    DS_FIELD_W(u8, state_va, 2, cur);
    if (lo != -1) {
        if ((s32)cur < hi) {
            return;
        }
        DS_FIELD_W(u8, state_va, 2, (u8)lo);
        DS_FIELD_W(u16, state_va, 0, DS_FIELD_R(u16, table_va, (u32)(lo * 2)));
        return;
    }
    {
        u32 last = (u32)DS_FIELD_R(u8, desc_va, 9) - 1u;
        if ((u32)cur < last) {
            return;
        }
        DS_FIELD_W(u8, state_va, 2, (u8)last);
        DS_FIELD_W(u16, state_va, 0,
                   DS_FIELD_R(u16, table_va, (u32)((u32)(u8)last * 2u)));
        if (idx != 0u) {
            return;
        }
        flags_va = DS_FIELD_R(ds_ptr, desc_va, 4);
        if ((s8)DS_FIELD_R(s8, flags_va, cur) != 0) {
            DS_FIELD_W(u8, rec_va, 0xb, (u8)(rflags | 4u));
            return;
        }
        func_020b7f90((u8)ch, 0);
    }
}
