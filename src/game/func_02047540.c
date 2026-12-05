/* Converted from lsw2-cpp (func_02047540) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Partial interface: unknown virtuals retain their observed vtable slots. */
/* Lowered decl-only C++ vtable class Obj to DS_VCALL */

typedef struct Entry {
    u8 b;
    u8 pad[0x23];
} Entry;

static inline void update_value(ds_ptr p, u16 v) {
    if (DS_FIELD_R(u16, p, 0xcau) != v) {
        DS_FIELD_W(u16, p, 0xcau, v);
        DS_FIELD_W(u8, p, 0xd0u, 1u);
    }
}

static inline void set_target(ds_ptr p, u16 v) {
    DS_FIELD_W(u16, p, 0x6b4u, v);
}

/* arg1 != 0: sets counter +0x17 to 3, flag +0x19 to 1 and the owner timer
 * +0x6c1 to 0. Otherwise ticks +0x6c1 down; while +0x17 is non-zero and
 * (+0x19 or owner +0x5d2 bit 0x800) is set, a running +0x6c1 sets +0x19,
 * else: if func_0204a590 yields a value at owner +0x5ce (its byte +0xd set;
 * it then copies its halfword +0xe over the +0xca default in a), stores a plus
 * func_0204a5bc(+0x5ce) at owner +0x6b4 and +0xca (marking +0xd0 when +0xca
 * changes); calls virtual slot 0x24 (0x48, 0, 1, 0) and func_02005854
 * (2nd/5th args 0, 4th 5, as func_0207fc34.c does); clears
 * +0x19, decrements +0x17 and reloads +0x6c1 with 4, or with the owner's
 * DS_ADDR(data_020f6bc0) row (index +0x6c3) when +0x17 reaches 0. Owner = arg0 +0x4;
 * every call sets owner +0x8 bit 0x200. */
void func_02047540(ds_ptr arg0, s32 arg1) {
    ds_ptr p = DS_FIELD_R(ds_ptr, arg0, 4u);
    DS_FIELD_R(u32, p, 8u) |= 0x200u;
    if (arg1 != 0) {
        DS_FIELD_W(u8, arg0, 0x17u, 3u);
        DS_FIELD_W(u8, arg0, 0x19u, 1u);
        DS_FIELD_W(u8, p, 0x6c1u, 0u);
        return;
    }
    if (DS_FIELD_R(u8, p, 0x6c1u) != 0u) {
        DS_FIELD_R(u8, p, 0x6c1u) -= 1u;
    }
    if (DS_FIELD_R(u8, arg0, 0x17u) == 0u) {
        return;
    }
    if (DS_FIELD_R(u8, arg0, 0x19u) == 0u) {
        if ((DS_FIELD_R(u16, p, 0x5d2u) & 0x800u) == 0u) {
            return;
        }
    }
    if (DS_FIELD_R(u8, p, 0x6c1u) != 0u) {
        DS_FIELD_W(u8, arg0, 0x19u, 1u);
        return;
    }
    {
        ds_ptr sp_mark = ds_stack_mark();
        ds_ptr buf_va = ds_stack_alloc(4u);
        ds_ptr a_va = buf_va;
        ds_ptr out_va = buf_va + 2u;

        DS_FIELD_W(u16, a_va, 0u, DS_FIELD_R(u16, p, 0xcau));
        if (func_0204a590(p + 0x5ceu, a_va) != 0u) {
            u16 s;
            func_0204a5bc(out_va, p + 0x5ceu);
            s = (u16)(DS_FIELD_R(u16, out_va, 0u) + DS_FIELD_R(u16, a_va, 0u));
            set_target(p, s);
            update_value(p, s);
        }
        ds_stack_restore(sp_mark);
    }
    DS_VCALL(p, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), p, 0x48, 0, 1, 0);
    func_02005854(p, 0u, 0, 5, 0);
    DS_FIELD_W(u8, arg0, 0x19u, 0u);
    DS_FIELD_R(u8, arg0, 0x17u) -= 1u;
    if (DS_FIELD_R(u8, arg0, 0x17u) != 0u) {
        DS_FIELD_W(u8, p, 0x6c1u, 4u);
        return;
    }
    DS_FIELD_W(u8, p, 0x6c1u, DS_PTR(Entry, DS_ADDR(data_020f6bc0))[DS_FIELD_R(u8, p, 0x6c3u)].b);
}
