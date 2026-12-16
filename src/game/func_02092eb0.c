/* Converted from lsw2-cpp (func_02092eb0) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct {
    s32 x;
    s32 y;
    s32 z;} Vec3;

typedef struct {
    ds_ptr vptr;
    s32 p0;
    s32 p1;
    s32 p2;
    s32 f10;
    s32 a0;
    s32 a1;
    s32 a2;
    s32 sum;
    u8 f24[4];
    s32 b0;
    s32 b1;
    s32 b2;} Obj;

typedef struct {
    s32 min[3];
    s32 max[3];} Box;

typedef struct {
    s32 a;
    s32 b;} Res;

static inline void vec_set(Vec3 *d, const Vec3 *s) {
    if (d != s) {
        d->x = s->x;
        d->y = s->y;
        d->z = s->z;
    }
}

enum {
    FX_SHIFT     = 12,
    FX_ROUND     = 0x800,
    OBJ_KIND_BOX = 5,
    MIN_OVERLAP  = 0x2000,
};

static inline s32 fx_mul(s32 a, s32 b) {
    return (s32) (((s64) a * b + FX_ROUND) >> FX_SHIFT);
}

/* Moves the position arg1 by the displacement arg2. All objects whose address
 * is passed to a DS function live in DS scratch so their ds_ptr is exact.
 * Control flow (the if/else and the do-while box clear) is exactly the ARM's. */
void game_physics_move_with_collision(ds_ptr arg0_va, ds_ptr arg1_va, ds_ptr arg2_va) {
    Vec3 *arg1 = (arg1_va != 0u) ? DS_PTR(Vec3, arg1_va) : NULL;
    Vec3 *arg2 = (arg2_va != 0u) ? DS_PTR(Vec3, arg2_va) : NULL;
    ds_ptr mark = ds_stack_mark();
    ds_ptr cz_va = ds_stack_alloc(4u);
    ds_ptr cy_va = ds_stack_alloc(4u);
    ds_ptr cx_va = ds_stack_alloc(4u);
    ds_ptr ext_va = ds_stack_alloc((u32)sizeof(Vec3));
    ds_ptr o_va = ds_stack_alloc((u32)sizeof(Obj));
    ds_ptr box_va = ds_stack_alloc((u32)sizeof(Box));
    ds_ptr r_va = ds_stack_alloc((u32)sizeof(Res));
    ds_ptr t_va = ds_stack_alloc((u32)sizeof(Vec3));
    ds_ptr w_va = ds_stack_alloc((u32)sizeof(Vec3));
    Vec3 *ext = DS_PTR(Vec3, ext_va);
    Obj *o = DS_PTR(Obj, o_va);
    Res *r = DS_PTR(Res, r_va);
    Vec3 *t = DS_PTR(Vec3, t_va);
    Vec3 *w = DS_PTR(Vec3, w_va);
    ds_ptr in_va;
    Vec3 d;
    Vec3 s;
    s32 *p;

    in_va = DS_FIELD_R(ds_ptr, arg0_va, 0x68u);
    if (DS_FIELD_R(s32, in_va, 0x388u) != 0) {
        func_02007f24(cz_va, 0.25);
        func_02007f24(cy_va, 0.25);
        func_02007f24(cx_va, 0.25);
        ext->x = DS_FIELD_R(s32, cx_va, 0u);
        ext->y = DS_FIELD_R(s32, cy_va, 0u);
        ext->z = DS_FIELD_R(s32, cz_va, 0u);
        o->vptr = DS_ADDR(data_020fcd18);
        o->p0 = arg1->x;
        o->p1 = arg1->y;
        o->p2 = arg1->z;
        o->f10 = 0;
        o->a0 = 0;
        o->a1 = 0;
        o->a2 = 0;
        o->sum = 0;
        func_0200af88(o_va + 0x24u, -1);
        o->f24[2] = 0;
        o->vptr = DS_ADDR(data_020fe438);
        o->b0 = 0;
        o->b1 = 0;
        o->b2 = 0;
        o->f24[1] = OBJ_KIND_BOX;
        func_0204c594(o_va, ext_va);
        p = DS_PTR(s32, box_va);
        do {
            *p++ = 0;
        } while (p < DS_PTR(s32, box_va + (u32)sizeof(Box)));
        func_0204c6e8(box_va, o_va);
        func_01ff9188(r_va, DS_FIELD_R(s32, in_va, 0x388u), box_va, arg2_va);

        d.x = arg2->x;
        d.y = arg2->y;
        d.z = arg2->z;
        s.x = DS_FIELD_R(s32, DS_ADDR(data_020ff9b4), 0);
        s.y = DS_FIELD_R(s32, DS_ADDR(data_020ff9b4), 4);
        s.z = DS_FIELD_R(s32, DS_ADDR(data_020ff9b4), 8);
        w->x = s.x;
        w->y = s.y;
        w->z = s.z;
        if (r->b < MIN_OVERLAP) {
            t->x = fx_mul(d.x, r->b);
            t->y = fx_mul(d.y, r->b);
            t->z = fx_mul(d.z, r->b);
            vec_set(w, t);
            func_0204c74c(box_va, w_va, box_va);
            s.x += w->x;
            s.y += w->y;
            s.z += w->z;
        } else {
            vec_set(&s, &d);
        }
        arg1->x += s.x;
        arg1->y += s.y;
        arg1->z += s.z;
    } else {
        arg1->x += arg2->x;
        arg1->y += arg2->y;
        arg1->z += arg2->z;
    }
    ds_stack_restore(mark);
}
