/* Converted from lsw2-cpp (func_0203668c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct Obj {
    ds_ptr vptr;
    s32 f04;
    u8 f08[4];
    u8 f0c;
    u8 f0d;
    u16 f0e;
    s32 f10[2];
    s32 f18[2];
    u8 f20;
    u8 f21;
    u8 f22;
} Obj;

typedef struct {
    ds_ptr head;
    ds_ptr y;
} Pair;

s32 func_0203668c(ds_ptr o_va, s32 a1, ds_ptr a2, ds_ptr a3) {
    Obj *o = (o_va != 0u) ? DS_PTR(Obj, o_va) : NULL;
    ds_ptr mark = ds_stack_mark();
    ds_ptr l2_va = ds_stack_alloc((u32) sizeof(Pair));
    ds_ptr l1_va = ds_stack_alloc((u32) sizeof(Pair));
    Pair *l2 = DS_PTR(Pair, l2_va);
    Pair *l1 = DS_PTR(Pair, l1_va);
    s32 *n;
    s32 *r1;
    ds_ptr q;
    s32 *h;

    o->vptr = DS_ADDR(data_020fdbc4);
    o->f04  = a1;
    o->f0c  = 0;
    o->f0d  = 0;
    o->vptr = DS_ADDR(data_020fdf58);
    func_0202d790(l2_va, a2);
    n = o->f10;
    h = DS_PTR(s32, l2->head);
    if (l2->head != 0u) {
        n[0] = (s32) l2->head;
        n[1] = *h;
        *h = (s32) (o_va + 0x10u);
    } else {
        n[0] = 0;
        n[1] = 0;
    }
    r1 = h;
    if (l2->head != 0u) {
        q = (ds_ptr) *r1;
        if (q != l2_va) {
            do {
                r1 = DS_PTR(s32, q + 4u);
                q = (ds_ptr) *r1;
            } while (q != l2_va);
        }
        *r1 = (s32) l2->y;
    }
    func_020367b8(l1_va, a3);
    n = o->f18;
    h = DS_PTR(s32, l1->head);
    if (l1->head != 0u) {
        n[0] = (s32) l1->head;
        n[1] = *h;
        *h = (s32) (o_va + 0x18u);
    } else {
        n[0] = 0;
        n[1] = 0;
    }
    r1 = h;
    if (l1->head != 0u) {
        q = (ds_ptr) *r1;
        if (q != l1_va) {
            do {
                r1 = DS_PTR(s32, q + 4u);
                q = (ds_ptr) *r1;
            } while (q != l1_va);
        }
        *r1 = (s32) l1->y;
    }
    o->f20 = 0;
    o->f21 = 0;
    o->f22 = 0;
    ds_stack_restore(mark);
    return (s32) o_va;
}
