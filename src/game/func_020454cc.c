/* Converted from lsw2-cpp (func_020454cc) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

enum {
    SELF_ENT       = 0x04,
    SELF_FC        = 0x0c,
    SELF_STATE     = 0x0d,
    SELF_IDX       = 0x0e,
    SELF_COUNT     = 0x0f,
    SELF_LIMIT     = 0x10,
    SELF_LOOP      = 0x11,
    SELF_F12       = 0x12,
    SELF_LINK      = 0x14,
    SELF_LINK_NEXT = 0x18,

    OWNER_F8           = 0x08,
    ENT_FLAGS14E       = 0x14e,
    ENT_FLAGS186       = 0x186,
    ENT_MASK1A8        = 0x1a8,
    ENT_SUB            = 0x5ce,
    ENT_SUB_F9         = 0x5d7,
    ENT_TURN           = 0x6b4,

    OWNER_DETACH_FLAGS = 0x802,
    TURN_ARG           = 0xe38,
    ROW_STRIDE         = 20,
    CELL_STRIDE        = 8
};

/*
 * Update step, referenced from the pointer table data_020fe2d0. Steps:
 * 1. If the linked owner has any OWNER_DETACH_FLAGS bit set, unlink from it.
 * 2. STATE_INIT: start the entity animation picked from DS_ADDR(data_020f6af8) by idx and
 *    f12 (virtual slot 0x24), call func_02006b24, take the next idx from
 *    DS_ADDR(data_020f6afc), enter STATE_ACTIVE and clear f12.
 * 3. STATE_ACTIVE: unless func_0204a880(&ent->sub) returns nonzero, store the
 *    value func_0201811c computes into ent->turn, then pass ent->turn and 0xe38
 *    to func_02018210.
 * 4. Depending on entity flag bits and sub.f9, call func_0204a400 with mode 1
 *    (count == 0) or 2 (idx != 9); then either advance count and call virtual
 *    slot 0x08, or set fc bit 0, clear mask1a8 bit 8 and call func_0204a400
 *    with mode 3 (and func_0204a544 when func_0204a530 says so).
 * 5. Tail at 0x364: if entity flag bit 1 at +0x14e is clear, return immediately;
 *    otherwise set fc bit 0 and clear mask1a8 bit 8.
 */
void func_020454cc(ds_ptr self)
{
    ds_ptr head_va;
    ds_ptr owner_va;
    ds_ptr ent_va;
    u8 state;
    u32 sel;
    u32 anim;
    u32 flags;

    head_va = DS_FIELD_R(ds_ptr, self, SELF_LINK);
    owner_va = (head_va != 0u) ? (head_va - 4u) : 0u;
    if (owner_va != 0u &&
        (DS_FIELD_R(u32, owner_va, OWNER_F8) & (u32)OWNER_DETACH_FLAGS) != 0u) {
        if (head_va != 0u) {
            ds_ptr link_va = self + SELF_LINK;
            ds_ptr cur = DS_FIELD_R(ds_ptr, head_va, 0);
            ds_ptr next = DS_FIELD_R(ds_ptr, link_va, SELF_LINK_NEXT - SELF_LINK);
            if (cur == link_va) {
                DS_FIELD_W(ds_ptr, head_va, 0, next);
            } else {
                ds_ptr p;
                do {
                    p = cur + 4u;
                    cur = DS_FIELD_R(ds_ptr, cur, 4);
                } while (cur != link_va);
                DS_FIELD_W(ds_ptr, p, 0, next);
            }
        }
        DS_FIELD_W(ds_ptr, self, SELF_LINK, 0u);
        DS_FIELD_W(ds_ptr, self, SELF_LINK_NEXT, 0u);
    }

    state = DS_FIELD_R(u8, self, SELF_STATE);
    if (state == 0u) {
        u32 idx = (u32)DS_FIELD_R(u8, self, SELF_IDX);
        sel = (DS_FIELD_R(u8, self, SELF_F12) != 0u) ? 1u : 0u;
        anim = DS_FIELD_R(u32, DS_ADDR(data_020f6af8) + idx * (u32)ROW_STRIDE,
                          sel * (u32)CELL_STRIDE);
        ent_va = DS_FIELD_R(ds_ptr, self, SELF_ENT);
        DS_VCALL(ent_va, 0x24u, void (*)(ds_ptr, u32, s32, s32, s32),
                 ent_va, anim, 0, 1, 0);
        func_02006b24(ent_va);
        DS_FIELD_W(u8, self, SELF_IDX,
                   (u8)DS_FIELD_R(u32, DS_ADDR(data_020f6afc) + idx * (u32)ROW_STRIDE,
                                  sel * (u32)CELL_STRIDE));
        DS_FIELD_W(u8, self, SELF_STATE, 1u);
        DS_FIELD_W(u8, self, SELF_F12, 0u);
        return;
    }
    if (state != 1u) {
        return;
    }

    ent_va = DS_FIELD_R(ds_ptr, self, SELF_ENT);
    if (func_0204a880(ent_va + ENT_SUB) == 0) {
        head_va = DS_FIELD_R(ds_ptr, self, SELF_LINK);
        owner_va = (head_va != 0u) ? (head_va - 4u) : 0u;
        if (owner_va != 0u) {
            ds_ptr mark = ds_stack_mark();
            ds_ptr res_va = ds_stack_alloc(2u);
            func_0201811c(res_va, ent_va, owner_va, 0);
            DS_FIELD_W(u16, ent_va, ENT_TURN, DS_FIELD_R(u16, res_va, 0));
            ds_stack_restore(mark);
        }
    }
    func_02018210(ent_va, DS_FIELD_R(u16, ent_va, ENT_TURN), (u16)TURN_ARG);

    flags = DS_FIELD_R(u16, ent_va, ENT_FLAGS186);
    if ((flags & (1u << 8)) != 0u && DS_FIELD_R(u8, ent_va, ENT_SUB_F9) != 1u) {
        if (DS_FIELD_R(u8, self, SELF_COUNT) == 0u) {
            func_0204a400(ent_va + ENT_SUB, ent_va, 1);
            DS_FIELD_W(u8, self, SELF_F12, 1u);
        } else if (DS_FIELD_R(u8, self, SELF_IDX) != 9u) {
            func_0204a400(ent_va + ENT_SUB, ent_va, 2);
            DS_FIELD_W(u8, self, SELF_F12, 1u);
        }
    } else if ((flags & (1u << 2)) != 0u && DS_FIELD_R(u8, ent_va, ENT_SUB_F9) != 1u) {
        if (DS_FIELD_R(u8, self, SELF_COUNT) == 0u) {
            func_0204a400(ent_va + ENT_SUB, ent_va, 1);
        } else if (DS_FIELD_R(u8, self, SELF_IDX) != 9u) {
            func_0204a400(ent_va + ENT_SUB, ent_va, 2);
        }
    }

    if (DS_FIELD_R(u8, self, SELF_IDX) != 9u &&
        (DS_FIELD_R(u16, ent_va, ENT_FLAGS186) & (1u << 3)) != 0u) {
        if (DS_FIELD_R(u8, ent_va, ENT_SUB_F9) == 1u ||
            DS_FIELD_R(u8, self, SELF_LOOP) != 0u) {
            u8 count = (u8)(DS_FIELD_R(u8, self, SELF_COUNT) + 1u);
            DS_FIELD_W(u8, self, SELF_COUNT, count);
            if (DS_FIELD_R(u8, self, SELF_LOOP) != 0u &&
                (s32)count >= (s32)DS_FIELD_R(u8, self, SELF_LIMIT) - 1) {
                DS_FIELD_W(u8, self, SELF_LOOP, 0u);
            }
            DS_VCALL(self, 0x8u, void (*)(ds_ptr), self);
        } else {
            DS_FIELD_W(u8, self, SELF_FC,
                       (u8)(DS_FIELD_R(u8, self, SELF_FC) | 1u));
            DS_FIELD_W(u16, ent_va, ENT_MASK1A8,
                       (u16)(DS_FIELD_R(u16, ent_va, ENT_MASK1A8) & ~0x100u));
            func_0204a400(ent_va + ENT_SUB, ent_va, 3);
            if (func_0204a530(ent_va + ENT_SUB) != 0) {
                func_0204a544(ent_va + ENT_SUB, ent_va);
            }
        }
    }

    /* 0x364 tail: bit 1 clear returns before fc/mask are touched. */
    if ((DS_FIELD_R(u16, ent_va, ENT_FLAGS14E) & (1u << 1)) != 0u) {
        DS_FIELD_W(u8, self, SELF_FC, (u8)(DS_FIELD_R(u8, self, SELF_FC) | 1u));
        DS_FIELD_W(u16, ent_va, ENT_MASK1A8,
                   (u16)(DS_FIELD_R(u16, ent_va, ENT_MASK1A8) & ~0x100u));
    }
}
