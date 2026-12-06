/* Converted from lsw2-cpp (func_0200a3fc) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct {
    s32 x;
    s32 y;
    s32 z;} Vec3;

typedef struct {
    ds_ptr vptr;
    Vec3 pos;
    s32 f10;
    Vec3 a;
    s32 sum;
    s8 flags[4];} Shape;

typedef struct {
    Shape base;
    Vec3 b;} BoxShape;

typedef struct {
    BoxShape shape;
    u16 angle;} Box;

static inline void vec_assign(Vec3 *d, const Vec3 *v) {
    if (d != v) {
        d->x = v->x;
        d->y = v->y;
        d->z = v->z;
    }
}

static inline void shape_init(ds_ptr sh_va) {
    Shape *sh = DS_PTR(Shape, sh_va);
    sh->vptr  = DS_ADDR(data_020fcd18);
    sh->pos.x = 0;
    sh->pos.y = 0;
    sh->pos.z = 0;
    sh->f10   = 0;
    sh->a.x   = 0;
    sh->a.y   = 0;
    sh->a.z   = 0;
    sh->sum   = 0;
    func_0200af88(sh_va + (u32)offsetof(Shape, flags), -1);
    sh->flags[2] = 0;
}

static inline void box_shape_init(ds_ptr bs_va) {
    BoxShape *bs = DS_PTR(BoxShape, bs_va);
    shape_init(bs_va);
    bs->base.vptr     = DS_ADDR(data_020fe438);
    bs->b.x           = 0;
    bs->b.y           = 0;
    bs->b.z           = 0;
    bs->base.flags[1] = 5;
}

static inline void rot_fwd(Vec3 *o, s32 x, s32 z, s32 s, s32 c, s32 y) {
    o->x = (s32) (((s64) x * c + 0x800) >> 12) - (s32) (((s64) z * s + 0x800) >> 12);
    o->y = y;
    o->z = (s32) (((s64) z * c + 0x800) >> 12) + (s32) (((s64) x * s + 0x800) >> 12);
}

static inline void rot_vel(Vec3 *o, const Vec3 *v, s32 s, s32 c) {
    s32 x = v->x;
    s32 z = v->z;
    s32 nx;
    s32 nz;

    nx = (s32) (((s64) x * s + 0x800) >> 12);
    nz = (s32) (((s64) z * c + 0x800) >> 12);
    nz += nx;
    nx = (s32) ((s * (s64) z + 0x800) >> 12);
    nx = (s32) (((s64) x * (s64) c + 0x800) >> 12) - nx;
    o->x = nx;
    o->y = v->y;
    o->z = nz;
}

static inline void vec_add3(Vec3 *o, const Vec3 *a, s32 bx, s32 by, s32 bz) {
    s32 z = a->z + bz;
    s32 y = a->y + by;
    s32 x = a->x + bx;
    o->x  = x;
    o->y  = y;
    o->z  = z;
}

static inline void rot_inv(Vec3 *o, const Vec3 *v, s64 s, s64 c) {
    s64 x = v->x;
    s64 z = v->z;
    o->x  = (s32) ((x * c + 0x800) >> 12) + (s32) ((z * s + 0x800) >> 12);
    o->y  = v->y;
    o->z  = (s32) ((z * c + 0x800) >> 12) - (s32) ((x * s + 0x800) >> 12);
}

void func_0200a3fc(ds_ptr out, ds_ptr a1_va, ds_ptr a2_va, ds_ptr a3) {
    Box *a1 = (a1_va != 0u) ? DS_PTR(Box, a1_va) : NULL;
    BoxShape *a2 = (a2_va != 0u) ? DS_PTR(BoxShape, a2_va) : NULL;
    ds_ptr mark = ds_stack_mark();
    ds_ptr pos_va = ds_stack_alloc((u32)sizeof(Vec3));
    ds_ptr vel_va = ds_stack_alloc((u32)sizeof(Vec3));
    ds_ptr o_va   = ds_stack_alloc((u32)sizeof(BoxShape));
    ds_ptr sum_va = ds_stack_alloc((u32)sizeof(Vec3));
    ds_ptr hit_va = ds_stack_alloc((u32)sizeof(Vec3));
    Vec3 *pos = DS_PTR(Vec3, pos_va);
    Vec3 *vel = DS_PTR(Vec3, vel_va);
    BoxShape *o = DS_PTR(BoxShape, o_va);
    Vec3 *sum = DS_PTR(Vec3, sum_va);
    Vec3 *hit = DS_PTR(Vec3, hit_va);
    s32 idx;
    s32 s;
    s32 c;

    hit->x = 0;
    hit->y = 0;
    hit->z = 0;
    idx = (a1->angle >> 4) * 2;
    s   = DS_FIELD_R(s16, DS_ADDR(data_020f88c4), (u32)(idx * 2));
    c   = DS_FIELD_R(s16, DS_ADDR(data_020f88c4), (u32)((idx + 1) * 2));
    rot_fwd(pos, a2->base.pos.x - a1->shape.base.pos.x, a2->base.pos.z - a1->shape.base.pos.z, s, c,
            a2->base.pos.y - a1->shape.base.pos.y);
    rot_vel(vel, DS_PTR(const Vec3, a3), s, c);

    box_shape_init(o_va);
    vec_assign(&o->base.pos, DS_PTR(const Vec3, DS_ADDR(data_020ff9b4)));
    vec_add3(sum, &a1->shape.b, a2->b.y, a2->b.x, a2->b.y);
    func_0204c594(o_va, sum_va);
    func_02009770(hit_va, pos_va, vel_va, o_va);

    rot_inv(DS_PTR(Vec3, out), hit, s, c);
    ds_stack_restore(mark);
}
