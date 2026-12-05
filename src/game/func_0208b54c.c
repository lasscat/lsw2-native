/* Converted from lsw2-cpp (func_0208b54c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Intrusive list slots and links hold 32-bit DS addresses. */
typedef void (*Method)(ds_ptr);

/* Remove the link at l_va from the chain whose owner->head fields point at it. */
static inline void link_unlink(ds_ptr l_va) {
    ds_ptr p_va = DS_FIELD_R(ds_ptr, l_va, 0);
    if (p_va != 0u) {
        ds_ptr cur = DS_FIELD_R(ds_ptr, p_va, 0);
        while (cur != l_va) {
            p_va = (ds_ptr) ((u32) cur + 4u);
            cur = DS_FIELD_R(ds_ptr, cur, 4);
        }
        DS_FIELD_W(ds_ptr, p_va, 0, DS_FIELD_R(ds_ptr, l_va, 4));
    }
}

static inline void link_set(ds_ptr l_va, ds_ptr nh_va) {
    link_unlink(l_va);
    if (nh_va != 0u) {
        DS_FIELD_W(ds_ptr, l_va, 0, nh_va);
        DS_FIELD_W(ds_ptr, l_va, 4, DS_FIELD_R(ds_ptr, nh_va, 0));
        DS_FIELD_W(ds_ptr, nh_va, 0, l_va); /* &l->head == l_va */
    } else {
        DS_FIELD_W(ds_ptr, l_va, 0, 0u);
        DS_FIELD_W(ds_ptr, l_va, 4, 0u);
    }
}

void func_0208b54c(ds_ptr self_va, ds_ptr arg1_va) {
    ds_ptr link_va = (ds_ptr) ((u32) self_va + 0x6cu);
    ds_ptr mark;
    ds_ptr tmp_va;
    s32 base;
    ds_ptr q_va;
    u32 nh;
    u32 i;
    u8 count;

    if ((DS_FIELD_R(u32, self_va, 0x78) & 0x14u) != 0u) {
        return;
    }
    if (arg1_va == 0u) {
        link_set(link_va, 0u);
        base = func_02053b14((u32) self_va + 8u);
        count = DS_FIELD_R(u8, self_va, 0x8d);
        q_va = (ds_ptr) ((u32) base + 0x5a0u
                         - ((u32) count >> 1) * 4u);
        for (i = 0; i < count; i++) {
            DS_FIELD_W(u16, q_va, 0, 0x40u);
            DS_FIELD_W(u16, q_va, 2, 0x40u);
            DS_FIELD_W(u16, q_va, 0x40u, 0x40u);
            DS_FIELD_W(u16, q_va, 0x42u, 0x40u);
            q_va = (ds_ptr) ((u32) q_va + 4u);
        }
        {
            ds_ptr obj_va = DS_FIELD_R(ds_ptr, self_va, 0x5cu);
            if (obj_va != 0u) {
                DS_VCALL(obj_va, 4, Method, obj_va);
            }
            DS_FIELD_W(ds_ptr, self_va, 0x5cu, 0u);
            obj_va = DS_FIELD_R(ds_ptr, self_va, 0x60u);
            if (obj_va != 0u) {
                DS_VCALL(obj_va, 4, Method, obj_va);
            }
            DS_FIELD_W(ds_ptr, self_va, 0x60u, 0u);
        }
        DS_FIELD_W(u32, self_va, 0x78,
                   DS_FIELD_R(u32, self_va, 0x78) & ~8u);
    } else {
        mark = ds_stack_mark();
        tmp_va = ds_stack_alloc(8u); /* ARM sp+0: Link passed as a DS address */
        func_0202d790(tmp_va, arg1_va);

        /* link_owner(&tmp): owner = tmp.head - 4, then &owner->head = +4. */
        nh = DS_FIELD_R(ds_ptr, tmp_va, 0);
        if (nh != 0u) {
            nh -= 4u;
            if (nh != 0u) {
                nh += 4u;
            }
        }
        link_set(link_va, (ds_ptr) nh);
        link_unlink(tmp_va);

        {
            ds_ptr head_va = DS_FIELD_R(ds_ptr, link_va, 0);
            ds_ptr owner_va = (head_va != 0u)
                            ? (ds_ptr) ((u32) head_va - 4u) : 0u;
            DS_FIELD_W(u8, self_va, 0x8d,
                       (u8) DS_FIELD_R(s16, owner_va, 0x6b8));
        }
        DS_FIELD_W(u8, self_va, 0x8c, 0xffu);
        DS_FIELD_W(u32, self_va, 0x78,
                   DS_FIELD_R(u32, self_va, 0x78) | 8u);
        func_0208b76c(self_va, DS_FIELD_R(u8, arg1_va, 0x6bb), 1u);
        ds_stack_restore(mark);
    }
    DS_FIELD_W(u8, self_va, 0x8e, 0xffu);
    DS_FIELD_W(u8, self_va, 0x8c, 0xffu);
}
