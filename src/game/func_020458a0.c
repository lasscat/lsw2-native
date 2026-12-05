/* Converted from lsw2-cpp (func_020458a0) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* All DS-resident slots stay ds_ptr; translate only at the point of access. */
static inline void link_set(ds_ptr l, ds_ptr owner) {
    ds_ptr cur;
    ds_ptr new_head;
    ds_ptr p;

    p        = DS_FIELD_R(ds_ptr, l, 0x0);                    /* l->head */
    new_head = (owner != 0u) ? (owner + 0x4u) : 0u;           /* &owner->head (head at +4) */
    if (p != 0u) {
        cur = DS_FIELD_R(ds_ptr, p, 0x0);                     /* *p */
        if (cur != l) {                                       /* cur != &l->head (head at +0) */
            do {
                p   = cur + 0x4u;                             /* &cur->next */
                cur = DS_FIELD_R(ds_ptr, cur, 0x4u);          /* cur->next */
            } while (cur != l);
        }
        DS_FIELD_W(ds_ptr, p, 0x0, DS_FIELD_R(ds_ptr, l, 0x4u)); /* *p = l->next */
    }
    if (new_head != 0u) {
        DS_FIELD_W(ds_ptr, l, 0x0, new_head);                 /* l->head = new_head */
        DS_FIELD_W(ds_ptr, l, 0x4u, DS_FIELD_R(ds_ptr, new_head, 0x0)); /* l->next = *new_head */
        DS_FIELD_W(ds_ptr, new_head, 0x0, l);                 /* *new_head = l */
    } else {
        DS_FIELD_W(ds_ptr, l, 0x0, 0u);                       /* l->head = NULL */
        DS_FIELD_W(ds_ptr, l, 0x4u, 0u);                      /* l->next = NULL */
    }
}

void func_020458a0(ds_ptr arg0_va) {
    ds_ptr f4;
    u8 idx;
    u8 val;

    f4  = DS_FIELD_R(ds_ptr, arg0_va, 0x4u);                  /* arg0->f4 */
    idx = DS_FIELD_R(u8, f4, 0x6c3u);                         /* f4->f6C3 */
    DS_FIELD_W(u8, arg0_va, 0xdu, 0u);                        /* arg0->fD = 0 */
    val = DS_FIELD_R(u8, (DS_ADDR(data_020f6bab) + (u32)idx * 0x24u), 0u); /* table[idx].v */
    DS_FIELD_W(u32, f4, 0x8u, DS_FIELD_R(u32, f4, 0x8u) | 0x200u);        /* f4->f8 |= 0x200 */
    func_0204a1c4(f4 + 0x5CEu);                               /* f4 + 0xce + 0x500 */
    link_set(arg0_va + 0x14u, 0u);                            /* &arg0->link, owner = NULL */
    switch (val) {
        case 0:
        case 2:
        case 3:
            func_02045990(arg0_va);
            break;
        case 1:
            func_02045cf0(arg0_va);
            break;
        default:
            DS_FIELD_W(u8, arg0_va, 0xcu, DS_FIELD_R(u8, arg0_va, 0xcu) | 1u); /* fC |= 1 */
            break;
    }
}
