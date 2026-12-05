/* Converted from lsw2-cpp (func_02031214) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct HalfWord {
    u16 v;
} HalfWord;

typedef struct Vec3 {
    s32 x, y, z;
} Vec3;

typedef struct Fx {
    s32 v;
} Fx;

typedef struct VecFx {
    Fx x, y, z;
} VecFx;

typedef struct Plane {
    s32 d;
    VecFx n;
} Plane;

typedef struct Box {
    s32 min[3];
    s32 max[3];
} Box;

typedef struct Res {
    ds_ptr tri;
    s32 dist;
} Res;

typedef struct Mesh {
    u8 pad[0x10];
    s32 tri_ofs;
} Mesh;

typedef struct World {
    s32 f0;
    ds_ptr mesh;
} World;

typedef struct Obj {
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
    s32 b2;
} Obj;

typedef struct Shape {
    s32 f0;
    s32 x;
    s32 y;
    s32 z;
    s32 f10;
    s32 f14;
} Shape;

typedef struct Body {
    u8 pad0[0x20];
    ds_ptr shape;
    u8 pad24[0xb0 - 0x24];
    Vec3 pos;
    u8 padbc[0xca - 0xbc];
    HalfWord ang;
    u8 padcc[4];
    u8 dirty;
} Body;

typedef struct Actor {
    s32 f0;
    ds_ptr body;
    u8 pad8[8];
    s32 speed;
} Actor;

typedef struct Inner {
    u8 pad[0x384];
    ds_ptr world;
} Inner;

typedef struct Glob {
    u8 pad[0x68];
    ds_ptr in;
} Glob;

enum {
    OBJ_KIND_BOX = 5,
    MIN_OVERLAP  = 0x2000
};

DS_STATIC_ASSERT(sizeof(Obj) == 0x34, "Obj must be 52 bytes");
DS_STATIC_ASSERT(sizeof(Box) == 0x18, "Box must be 24 bytes");
DS_STATIC_ASSERT(sizeof(Plane) == 0x10, "Plane must be 16 bytes");
DS_STATIC_ASSERT(sizeof(Res) == 0x08, "Res must be 8 bytes");
DS_STATIC_ASSERT(offsetof(Body, dirty) == 0xd0, "Body.dirty must be at 0xd0");

static inline s32 fx_mul(s32 a, s32 b) {
    return (s32)(((s64)a * b + 0x800) >> 12);
}

static inline s32 fx_mul64(s32 a, s32 b) {
    return (s32)(((s64)a * (s64)b + 0x800) >> 12);
}

static inline void vec_set(Vec3 *d, const Vec3 *s) {
    if (d != s) {
        d->x = s->x;
        d->y = s->y;
        d->z = s->z;
    }
}

static inline void vec_add(Vec3 *out, const Vec3 *a, const Vec3 *b) {
    s32 z  = a->z + b->z;
    s32 y  = a->y + b->y;
    s32 x  = a->x + b->x;
    out->x = x;
    out->y = y;
    out->z = z;
}

static inline void actor_set_angle(const Actor *self, HalfWord a) {
    HalfWord v = a;
    Body *b    = DS_PTR(Body, self->body);
    if (b->ang.v != v.v) {
        b->ang   = v;
        b->dirty = 1;
    }
}

static inline HalfWord mk_ang(u16 v) {
    HalfWord h;
    h.v = v;
    return h;
}

static inline HalfWord *ang_init(HalfWord *d, u16 v) {
    d->v = v;
    return d;
}

static inline u16 ang_plus(u16 a, HalfWord b) {
    return (u16)(a + b.v);
}

static inline u16 ang_minus(u16 a, HalfWord b) {
    return (u16)(a - b.v);
}

static inline s16 ang_diff(u16 a, HalfWord b) {
    return (s16)(u16)(a - b.v);
}

static inline Vec3 *get_vel(const Actor *self, Vec3 *out) {
    const Body *b = DS_PTR(const Body, self->body);
    const s16 *trig = DS_PTR(const s16, DS_ADDR(data_020f88c4));
    out->x = fx_mul(self->speed, trig[(b->ang.v >> 4) * 2]);
    out->y = 0;
    out->z = fx_mul(self->speed, trig[(b->ang.v >> 4) * 2 + 1]);
    return out;
}

static inline ds_ptr hit_tri(const World *w, ds_ptr idx_va) {
    const Mesh *m = DS_PTR(const Mesh, w->mesh);
    u16 idx = DS_FIELD_R(u16, idx_va, 0u);
    return w->mesh + (u32)m->tri_ofs + (u32)idx * 12u;
}

static inline void side_off(Vec3 *out, u16 a) {
    const s16 *trig = DS_PTR(const s16, DS_ADDR(data_020f88c4));
    out->x = fx_mul64(trig[(a >> 4) * 2], 0x14000);
    out->y = 0;
    out->z = fx_mul64(trig[(a >> 4) * 2 + 1], 0x14000);
}

static inline void probe(ds_ptr res_va, ds_ptr world_va, ds_ptr box_va, ds_ptr dir_va) {
    func_01ff9188(res_va, world_va, box_va, dir_va);
}

typedef struct FxXZ {
    Fx x, z;
} FxXZ;

static inline u16 fx_atan2(Fx x, Fx z) {
    FxXZ v;
    v.z = z;
    v.x = x;
    return (u16)func_020985d8(v.x.v, v.z.v);
}

s32 func_02031214(ds_ptr self_va, u16 target, u16 step, ...) {
    const Actor *self = DS_PTR(const Actor, self_va);
    ds_ptr sp_mark = ds_stack_mark();
    ds_ptr o_va    = ds_stack_alloc((u32)sizeof(Obj));
    ds_ptr box_va  = ds_stack_alloc((u32)sizeof(Box));
    ds_ptr dir_va  = ds_stack_alloc((u32)sizeof(Vec3));
    ds_ptr pl_va   = ds_stack_alloc((u32)sizeof(Plane));
    ds_ptr pl2_va  = ds_stack_alloc((u32)sizeof(Plane));
    ds_ptr tmp_va  = ds_stack_alloc((u32)sizeof(Vec3));
    ds_ptr p1_va   = ds_stack_alloc((u32)sizeof(Vec3));
    ds_ptr p2_va   = ds_stack_alloc((u32)sizeof(Vec3));
    ds_ptr p3_va   = ds_stack_alloc((u32)sizeof(Vec3));
    ds_ptr res_va  = ds_stack_alloc((u32)sizeof(Res));
    ds_ptr r1_va   = ds_stack_alloc((u32)sizeof(Res));
    ds_ptr r2_va   = ds_stack_alloc((u32)sizeof(Res));
    ds_ptr r3_va   = ds_stack_alloc((u32)sizeof(Res));
    ds_ptr off_va  = ds_stack_alloc((u32)sizeof(Vec3));

    Obj *o           = DS_PTR(Obj, o_va);
    Vec3 *dir        = DS_PTR(Vec3, dir_va);
    const Plane *pl  = DS_PTR(const Plane, pl_va);
    const Plane *pl2 = DS_PTR(const Plane, pl2_va);
    Vec3 *tmp        = DS_PTR(Vec3, tmp_va);
    Vec3 *p1         = DS_PTR(Vec3, p1_va);
    Vec3 *p2         = DS_PTR(Vec3, p2_va);
    Vec3 *p3         = DS_PTR(Vec3, p3_va);
    const Res *res   = DS_PTR(const Res, res_va);
    const Res *r1    = DS_PTR(const Res, r1_va);
    const Res *r2    = DS_PTR(const Res, r2_va);
    const Res *r3    = DS_PTR(const Res, r3_va);
    Vec3 *off        = DS_PTR(Vec3, off_va);

    HalfWord saved;
    s32 ret;
    ds_ptr world_va;
    const World *world;
    Body *body;
    const Shape *s;
    u16 face;

    body   = DS_PTR(Body, self->body);
    s      = DS_PTR(const Shape, body->shape);
    o->vptr = DS_ADDR(data_020fcd18);
    o->p0   = s->x;
    o->p1   = s->y;
    o->p2   = s->z;
    o->f10  = 0;
    o->a0   = 0;
    o->a1   = 0;
    o->a2   = 0;
    o->sum  = 0;
    func_0200af88(o_va + 0x24u, -1);
    o->f24[2] = 0;
    o->vptr   = DS_ADDR(data_020fe438);
    o->b0     = 0;
    o->b1     = 0;
    o->b2     = 0;
    o->f24[1] = OBJ_KIND_BOX;
    func_0204c594(o_va, body->shape + 0x14u);
    func_0204c6b8(box_va, o_va);

    world_va = DS_PTR(const Inner, DS_GLOBAL(Glob, data_0210930c).in)->world;
    world    = DS_PTR(const World, world_va);
    saved    = body->ang;
    ret      = func_02018210(self->body, target, step);

    get_vel(self, dir);
    func_01ff9188(res_va, world_va, box_va, dir_va);
    if (res->dist < MIN_OVERLAP) {
        func_0204c7b0(pl_va, hit_tri(world, res->tri));
        if (pl->n.y.v < DS_GLOBAL(s32, data_020fdd60)) {
            actor_set_angle(self, saved);
            vec_set(dir, get_vel(self, tmp));
            probe(res_va, world_va, box_va, dir_va);
            if (res->dist < MIN_OVERLAP) {
                func_0204c7b0(pl2_va, hit_tri(world, res->tri));
                if (pl2->n.y.v < DS_GLOBAL(s32, data_020fdd60)) {
                    HalfWord half;
                    ang_init(&half, 0x8000u);
                    face = ang_plus(fx_atan2(pl2->n.x, pl2->n.z), half);
                    if (ang_diff(face, body->ang) >= 0) {
                        HalfWord quarter = mk_ang(0x4000u);
                        side_off(off, ang_plus(face, quarter));
                        vec_add(p1, &body->pos, off);
                        func_0204f9bc(r1_va, world_va, self->body + 0xb0u, p1_va, 0);
                        if (r1->dist < MIN_OVERLAP) {
                            vec_add(p2, &body->pos, off);
                            func_0204f9bc(r2_va, world_va, self->body + 0xb0u, p2_va, 0);
                            if (r2->dist < MIN_OVERLAP) {
                                HalfWord na;
                                na.v = (u16)(body->ang.v + step);
                                actor_set_angle(self, na);
                                ret = 1;
                            } else {
                                HalfWord na;
                                na.v = (u16)(body->ang.v - step);
                                actor_set_angle(self, na);
                                ret = -1;
                            }
                        } else {
                            HalfWord na;
                            na.v = (u16)(body->ang.v + step);
                            actor_set_angle(self, na);
                            ret = 1;
                        }
                    } else {
                        HalfWord quarter = mk_ang(0x4000u);
                        side_off(off, ang_minus(face, quarter));
                        vec_add(p3, &body->pos, off);
                        func_0204f9bc(r3_va, world_va, self->body + 0xb0u, p3_va, 0);
                        if (r3->dist < MIN_OVERLAP) {
                            HalfWord na;
                            na.v = (u16)(body->ang.v + step);
                            actor_set_angle(self, na);
                            ret = 1;
                        } else {
                            HalfWord na;
                            na.v = (u16)(body->ang.v - step);
                            actor_set_angle(self, na);
                            ret = -1;
                        }
                    }
                }
            }
        }
    }
    ds_stack_restore(sp_mark);
    return ret;
}
