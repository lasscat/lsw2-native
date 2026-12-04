/* Converted from lsw2-cpp (func_020972e0) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

enum {
    SHAPE_FLAT_RADIUS = 1,
    SHAPE_CYLINDER    = 2
};

typedef struct V {
    s32 x;
    s32 y;
    s32 z;
} V;

typedef struct A {
    u8 pad0[4];
    V c;
    s32 r10;
    s32 r14;
    u8 pad18[7];
    u8 f1f;
    u8 pad20[12];
    u8 kind;
} A;

s32 func_020972e0(ds_ptr a_va, ds_ptr p_va) {
    A *a = (a_va != 0u) ? DS_PTR(A, a_va) : NULL;
    V *p = (p_va != 0u) ? DS_PTR(V, p_va) : NULL;
    ds_ptr sp_mark;
    ds_ptr flat_p_va;
    ds_ptr flat_c_va;
    ds_ptr half_va;
    V *flat_p;
    V *flat_c;
    s32 half0;
    s32 half1;
    s32 v;
    s32 limit;
    s32 ret;

    if (a->kind == SHAPE_FLAT_RADIUS) {
        sp_mark   = ds_stack_mark();
        flat_p_va = ds_stack_alloc(12u);
        flat_c_va = ds_stack_alloc(12u);
        flat_p    = DS_PTR(V, flat_p_va);
        flat_c    = DS_PTR(V, flat_c_va);
        flat_p->x = p->x;
        flat_p->y = p->y;
        flat_p->z = p->z;
        flat_p->y = 0;
        flat_c->x = a->c.x;
        flat_c->y = a->c.y;
        flat_c->z = a->c.z;
        flat_c->y = 0;
        if ((a->f1f != 0u && func_0200aef8(flat_c_va, flat_p_va, a->r14) != 0) ||
            func_0200aef8(a_va + 4u, p_va, a->r14) != 0) {
            ret = 1;
        } else {
            ret = 0;
        }
        ds_stack_restore(sp_mark);
        return ret;
    }
    if (a->kind == SHAPE_CYLINDER) {
        sp_mark   = ds_stack_mark();
        flat_p_va = ds_stack_alloc(12u);
        flat_c_va = ds_stack_alloc(12u);
        half_va   = ds_stack_alloc(4u);
        flat_p    = DS_PTR(V, flat_p_va);
        flat_c    = DS_PTR(V, flat_c_va);
        flat_p->x = p->x;
        flat_p->y = p->y;
        flat_p->z = p->z;
        flat_p->y = 0;
        flat_c->x = a->c.x;
        flat_c->y = a->c.y;
        flat_c->z = a->c.z;
        flat_c->y = 0;
        if (a->f1f != 0u && func_0200aef8(flat_c_va, flat_p_va, a->r10) != 0) {
            goto hit;
        }
        if (func_0200aef8(flat_c_va, flat_p_va, a->r10) == 0) {
            goto miss;
        }
        func_02007f24(half_va, 0.5);
        half0 = DS_FIELD_R(s32, half_va, 0);
        v     = (s32)(((s64)a->r14 * (s64)half0 + 0x800) >> 12);
        limit = a->c.y - v;
        if (p->y < limit) {
            goto miss;
        }
        func_02007f24(half_va, 0.5);
        half1 = DS_FIELD_R(s32, half_va, 0);
        v     = (s32)(((s64)a->r14 * (s64)half1 + 0x800) >> 12);
        limit = a->c.y + v;
        if (p->y > limit) {
            goto miss;
        }
    hit:
        ds_stack_restore(sp_mark);
        return 1;
    miss:
        ds_stack_restore(sp_mark);
        return 0;
    }
    return func_020964c8(a_va, p_va);
}
