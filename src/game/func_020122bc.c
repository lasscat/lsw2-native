/* Converted from lsw2-cpp (func_020122bc) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

// Virtual of the entity class built by func_02011384 (vtable data_020fcfb8 and the
// per-type vtables data_020fd260..data_020fd468 hold it). Same object layout as
// src/auto/func_02011384.cpp: +0x194 is the per-type word set there (f194), +0x212
// the type id passed to that constructor, +0x214 a state byte and +0x1d0 a list link.

typedef struct Link {
    ds_ptr head;
    ds_ptr next;} Link;
typedef struct Owner {
    u32 f0;
    ds_ptr head;} Owner;

// Partial interface: unknown virtuals keep their observed vtable slots.
/* Lowered decl-only C++ vtable class Obj to DS_VCALL */

// Same list helper as src/auto/func_02011384.cpp and func_020458a0.c: unlinks `l`
// from its current list, then puts it at the head of `owner`'s list, or clears
// the link when `owner` is null. The `void *` intermediate keeps the front end
// from propagating the null head into the second test (it is tested at run time).
static inline void link_set(ds_ptr l, ds_ptr owner) {
    ds_ptr cur;
    ds_ptr new_head;
    ds_ptr p;
    p        = DS_FIELD_R(ds_ptr, l, 0);
    new_head = owner != 0 ? (ds_ptr) ((u32) owner + 4) : 0;
    if (p != 0) {
        cur = DS_FIELD_R(ds_ptr, p, 0);
        if (cur != l) {
            do {
                p   = (ds_ptr) ((u32) cur + 4);
                cur = DS_FIELD_R(ds_ptr, cur, 4);
            } while (cur != l);
        }
        DS_FIELD_W(ds_ptr, p, 0, DS_FIELD_R(ds_ptr, l, 4));
    }
    if (new_head != 0) {
        DS_FIELD_W(ds_ptr, l, 0, new_head);
        DS_FIELD_W(ds_ptr, l, 4, DS_FIELD_R(ds_ptr, new_head, 0));
        DS_FIELD_W(ds_ptr, new_head, 0, l);
    } else {
        DS_FIELD_W(ds_ptr, l, 0, 0);
        DS_FIELD_W(ds_ptr, l, 4, 0);
    }
}
void func_020122bc(ds_ptr obj) {
    switch (DS_FIELD_R(u32, obj, 0x194)) {
        case 0x800:
            // Type ids 0xe0 and 0xe1 ((u16)(id - 0xe0) <= 1) get action 0x35.
            if ((u16) (DS_FIELD_R(u16, obj, 0x212) + 0xff20) <= 1) {
                DS_VCALL(obj, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), obj, 0x35, 0, 1, 0);
            } else {
                DS_VCALL(obj, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), obj, 0, 1, 1, 0);
            }
            DS_FIELD_W(s8, obj, 0x214, 0x10);
            DS_FIELD_W(s8, obj, 0x1ad, 0);
            link_set(obj + 0x1d0u, 0); // detach from its list
            break;
        case 0x200:
        case 0x400:
        case 0x600:
            DS_FIELD_W(s8, obj, 0x214, 0xb);
            DS_FIELD_W(s8, obj, 0x1ad, 0);
            link_set(obj + 0x1d0u, 0); // detach from its list
            return;
    }
}
