/* Converted from lsw2-cpp (func_01ff84bc) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct Vec3 {
    s32 x;
    s32 y;
    s32 z;
} Vec3;

typedef struct Shape {
    ds_ptr vptr;
    Vec3 pos;
    s32 f10;
    Vec3 a;
    s32 sum;
    s8 f24;
    s8 kind;
    s8 f26;
    s8 f27;
    s32 b0;
    s32 b1;
    s32 b2;
} Shape;

DS_STATIC_ASSERT(sizeof(Shape) == 0x34, "Shape must be 52 bytes");

static inline void vec_set(Vec3 *d, const Vec3 *s) {
    if (d != s) {
        d->x = s->x;
        d->y = s->y;
        d->z = s->z;
    }
}

static inline void make_box(ds_ptr o_va, ds_ptr cyl_va, ds_ptr hp_va) {
    Shape *o = DS_PTR(Shape, o_va);
    const Shape *cyl = DS_PTR(const Shape, cyl_va);
    Vec3 *hp = DS_PTR(Vec3, hp_va);

    o->vptr  = DS_ADDR(data_020fcd18);
    o->pos.x = 0;
    o->pos.y = 0;
    o->pos.z = 0;
    o->f10   = 0;
    o->a.x   = 0;
    o->a.y   = 0;
    o->a.z   = 0;
    o->sum   = 0;
    func_0200af88(o_va + 0x24u, -1);
    o->f26  = 0;
    o->vptr = DS_ADDR(data_020fe438);
    o->b0   = 0;
    o->b1   = 0;
    o->b2   = 0;
    o->kind = 5;
    vec_set(&o->pos, &cyl->pos);
    {
        s32 r = cyl->b1;
        s32 y = cyl->b0;
        hp->x = r;
        hp->y = y;
        hp->z = r;
    }
    func_0204c594(o_va, hp_va);
}

s32 func_01ff84bc(ds_ptr a_va, ds_ptr b_va) {
    Shape *a = DS_PTR(Shape, a_va);
    Shape *b = DS_PTR(Shape, b_va);
    s32 r = a->sum + b->sum;

    if (func_0200aef8(a_va + 4u, b_va + 4u, r) != 0) {
        switch (a->kind) {
            case 0:
                switch (b->kind) {
                    case 0:
                        return 1;
                    case 3:
                        return func_0204d3bc(a_va, b_va);
                    case 5:
                        return func_01ff9e38(b_va, a_va);
                    case 11:
                        return func_0204d784(b_va, a_va);
                }
                break;
            case 3:
                switch (b->kind) {
                    case 0:
                        return func_0204d3bc(b_va, a_va);
                    case 3:
                        return func_0204d6d4(a_va, b_va);
                    case 5: {
                        ds_ptr sp_mark = ds_stack_mark();
                        ds_ptr o_va = ds_stack_alloc((u32)sizeof(Shape));
                        ds_ptr h_va = ds_stack_alloc((u32)sizeof(Vec3));
                        s32 ret;
                        make_box(o_va, a_va, h_va);
                        ret = func_01ff9d4c(o_va, b_va);
                        ds_stack_restore(sp_mark);
                        return ret;
                    }
                    case 11:
                        return func_0204d904(b_va, a_va);
                }
                break;
            case 5:
                switch (b->kind) {
                    case 0:
                        return func_01ff9e38(a_va, b_va);
                    case 3: {
                        ds_ptr sp_mark = ds_stack_mark();
                        ds_ptr o_va = ds_stack_alloc((u32)sizeof(Shape));
                        ds_ptr h_va = ds_stack_alloc((u32)sizeof(Vec3));
                        s32 ret;
                        make_box(o_va, b_va, h_va);
                        ret = func_01ff9d4c(a_va, o_va);
                        ds_stack_restore(sp_mark);
                        return ret;
                    }
                    case 5:
                        return func_01ff9d4c(a_va, b_va);
                    case 11:
                        return 0;
                }
                break;
            case 11:
                switch (b->kind) {
                    case 0:
                        return func_0204d784(a_va, b_va);
                    case 3:
                        return func_0204d904(a_va, b_va);
                    case 5:
                        return 0;
                    case 11:
                        break;
                }
                break;
        }
    }
    return 0;
}
