/* Converted from lsw2-cpp (func_02031214) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct {
    u16 v;} HalfWord;

typedef struct {
    s32 x, y, z;} Vec3;

typedef struct {
    s32 v;} Fx;

typedef struct {
    Fx x, y, z;} VecFx;

typedef struct {
    s32 d;
    VecFx n;} Plane;

typedef struct {
    s32 min[3];
    s32 max[3];} Box;

typedef struct {
    ds_ptr tri;
    s32 dist;} Res;

typedef struct {
    s32 d;
    s16 n[3];} Tri;

typedef struct {
    u8 pad[0x10];
    s32 tri_ofs;} Mesh;

typedef struct {
    s32 f0;
    ds_ptr mesh;} World;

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
    s32 f0;
    s32 x;
    s32 y;
    s32 z;
    s32 f10;
    s32 f14;} Shape;

typedef struct {
    u8 pad0[0x20];
    ds_ptr shape;
    u8 pad24[0xb0 - 0x24];
    Vec3 pos;
    u8 padbc[0xca - 0xbc];
    HalfWord ang;
    u8 padcc[4];
    u8 dirty;} Body;

typedef struct {
    s32 f0;
    ds_ptr body;
    u8 pad8[8];
    s32 speed;} Actor;

typedef struct {
    u8 pad[0x384];
    ds_ptr world;} Inner;
typedef struct {
    u8 pad[0x68];
    ds_ptr in;} Glob;

enum {
    OBJ_KIND_BOX = 5,
    MIN_OVERLAP  = 0x2000,
};

static inline s32 fx_mul(s32 a, s32 b) {
    return (s32) (((s64) a * b + 0x800) >> 12);
}

static inline s32 fx_mul64(s32 a, s32 b) {
    return (s32) (((s64) a * (s64) b + 0x800) >> 12);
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

static inline void actor_set_angle(Actor *self, HalfWord a) {
    HalfWord v = a;
    Body *b    = self->body;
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
    return a + b.v;
}

static inline u16 ang_minus(u16 a, HalfWord b) {
    return a - b.v;
}

static inline s16 ang_diff(u16 a, HalfWord b) {
    return (s16) (u16) (a - b.v);
}

static inline Vec3 *get_vel(Actor *self, Vec3 *out) {
    Body *b = self->body;
    out->x  = fx_mul(self->speed, DS_ADDR(data_020f88c4)[(b->ang.v >> 4) * 2]);
    out->y  = 0;
    out->z  = fx_mul(self->speed, DS_ADDR(data_020f88c4)[(b->ang.v >> 4) * 2 + 1]);
    return out;
}

static inline Tri *hit_tri(World *w, u16 *idx) {
    Mesh *m = w->mesh;
    return (Tri *) ((u8 *) m + m->tri_ofs) + *idx;
}

static inline void side_off(Vec3 *out, u16 a) {
    out->x = fx_mul64(DS_ADDR(data_020f88c4)[(a >> 4) * 2], 0x14000);
    out->y = 0;
    out->z = fx_mul64(DS_ADDR(data_020f88c4)[(a >> 4) * 2 + 1], 0x14000);
}

static inline Res probe(World *w, Box *b, Vec3 *d) {
    return func_01ff9188(w, b, d);
}

typedef struct {
    Fx x, z;} FxXZ;

static inline u16 fx_atan2(Fx x, Fx z) {
    FxXZ v;
    v.z = z;
    v.x = x;
    return func_020985d8(v.x.v, v.z.v);
}

s32 func_02031214(ds_ptr self_va, u16 target, u16 step, ...) {
    Actor *self = (self_va != 0u) ? DS_PTR(Actor, self_va) : NULL;
    Obj o;
    Box box;
    Vec3 dir;
    Plane pl;
    Plane pl2;
    Vec3 tmp;
    Vec3 p1;
    Vec3 p2;
    Vec3 p3;
    Res res;
    Res r1;
    Res r2;
    Res r3;
    HalfWord saved;
    s32 ret;
    World *world;
    Shape *s;
    Vec3 off;
    u16 face;

    s      = self->body->shape;
    o.vptr = DS_ADDR(data_020fcd18);
    o.p0   = s->x;
    o.p1   = s->y;
    o.p2   = s->z;
    o.f10  = 0;
    o.a0   = 0;
    o.a1   = 0;
    o.a2   = 0;
    o.sum  = 0;
    func_0200af88((s8 *) &o.f24[0], -1);
    o.f24[2] = 0;
    o.vptr   = DS_ADDR(data_020fe438);
    o.b0     = 0;
    o.b1     = 0;
    o.b2     = 0;
    o.f24[1] = OBJ_KIND_BOX;
    func_0204c594(&o, &s->f14);
    func_0204c6b8(&box, &o);

    world = DS_GLOBAL(Glob, data_0210930c).in->world;
    saved = self->body->ang;
    ret   = func_02018210(self->body, target, step);

    get_vel(self, &dir);
    res = func_01ff9188(world, &box, &dir);
    if (res.dist < MIN_OVERLAP) {
        func_0204c7b0(&pl, hit_tri(world, res.tri));
        if (pl.n.y.v < DS_ADDR(data_020fdd60)[0]) {
            actor_set_angle(self, saved);
            vec_set(&dir, get_vel(self, &tmp));
            res = probe(world, &box, &dir);
            if (res.dist < MIN_OVERLAP) {
                func_0204c7b0(&pl2, hit_tri(world, res.tri));
                if (pl2.n.y.v < DS_ADDR(data_020fdd60)[0]) {
                    HalfWord half;
                    ang_init(&half, 0x8000);
                    face = ang_plus(fx_atan2(pl2.n.x, pl2.n.z), half);
                    if (ang_diff(face, self->body->ang) >= 0) {
                        HalfWord quarter = mk_ang(0x4000);
                        side_off(&off, ang_plus(face, quarter));
                        vec_add(&p1, &self->body->pos, &off);
                        func_0204f9bc(&r1, world, &self->body->pos, &p1, 0);
                        if (r1.dist < MIN_OVERLAP) {
                            vec_add(&p2, &self->body->pos, &off);
                            func_0204f9bc(&r2, world, &self->body->pos, &p2, 0);
                            if (r2.dist < MIN_OVERLAP) {
                                {
                                    HalfWord na;
                                    na.v = self->body->ang.v + step.v;
                                    actor_set_angle(self, na);
                                }
                                ret = 1;
                            } else {
                                {
                                    HalfWord na;
                                    na.v = self->body->ang.v - step.v;
                                    actor_set_angle(self, na);
                                }
                                ret = -1;
                            }
                        } else {
                            {
                                HalfWord na;
                                na.v = self->body->ang.v + step.v;
                                actor_set_angle(self, na);
                            }
                            ret = 1;
                        }
                    } else {
                        HalfWord quarter = mk_ang(0x4000);
                        side_off(&off, ang_minus(face, quarter));
                        vec_add(&p3, &self->body->pos, &off);
                        func_0204f9bc(&r3, world, &self->body->pos, &p3, 0);
                        if (r3.dist < MIN_OVERLAP) {
                            {
                                HalfWord na;
                                na.v = self->body->ang.v + step.v;
                                actor_set_angle(self, na);
                            }
                            ret = 1;
                        } else {
                            {
                                HalfWord na;
                                na.v = self->body->ang.v - step.v;
                                actor_set_angle(self, na);
                            }
                            ret = -1;
                        }
                    }
                }
            }
        }
    }
    return ret;
}
