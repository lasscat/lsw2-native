/* Converted from lsw2-cpp (func_02049854) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

enum {
    REG_DIVCNT      = 0x04000280,
    REG_DIV_NUMER   = 0x04000290,
    REG_DIV_DENOM   = 0x04000298,
    REG_DIV_RESULT  = 0x040002a0,
    REG_SQRTCNT     = 0x040002b0,
    REG_SQRT_RESULT = 0x040002b4,
    REG_SQRT_PARAM  = 0x040002b8,
    DIV_MODE_64_64  = 2,
    SQRT_MODE_64    = 1,
    MATH_BUSY       = 0x8000,
    FX_SHIFT        = 12,
    FX_HALF         = 0x800,
};

typedef struct {
    s32 x;
    s32 y;
    s32 z;} Vec3;

typedef struct {
    s32 v;} Fx;

typedef struct {
    u8 pad0[0xc];
    u16 state;
    u8 pad1[0x6c - 0xe];
    Vec3 vel;
    u8 pad2[0x6bb - 0x78];
    u8 kind;} Actor;

typedef struct {
    u8 pad[0x1bc];
    Vec3 a;
    Vec3 b;} Body;

typedef struct {
    ds_ptr body;
    s32 pad[2];} Entry;

typedef struct {
    ds_ptr owner;
    s32 pad;
    Entry entries[8];
    u8 count;} Group;

typedef struct {
    u8 pad0[4];
    ds_ptr other;
    u8 pad1[0x34 - 8];
    ds_ptr group;} Self;

static inline s32 fx_mul_p(s32 a, const Fx *b) {
    return (s32) (((s64) a * b->v + FX_HALF) >> FX_SHIFT);
}

static inline Fx fx_make(double v) {
    Fx r;

    func_02007f24(&r.v, v);
    return r;
}

static inline void vec_set(Vec3 *d, const Vec3 *s) {
    if (d != s) {
        d->x = s->x;
        d->y = s->y;
        d->z = s->z;
    }
}

static inline void vec_sub(Vec3 *d, const Vec3 *a, const Vec3 *b) {
    s32 z = a->z - b->z;
    s32 y = a->y - b->y;
    s32 x = a->x - b->x;
    d->x = x;
    d->y = y;
    d->z = z;
}

static inline s32 vec_dist(const Vec3 *a, const Vec3 *b) {
    s32 z = a->z - b->z;
    s32 y = a->y - b->y;
    s32 x = a->x - b->x;
    s64 t = (s64) x * x;
    t += (s64) y * y;
    t += (s64) z * z;
    (*(vu16 *) REG_SQRTCNT)   = SQRT_MODE_64;
    (*(u64 *) REG_SQRT_PARAM) = t << 2;
    while ((*(vu16 *) REG_SQRTCNT) & MATH_BUSY) {
    }
    return (s32) ((*(vu32 *) REG_SQRT_RESULT) + 1) >> 1;
}

static inline void vec_normalize(Vec3 *d, const Vec3 *s) {
    s64 t;
    s32 sqrt;
    s64 div;

    t = (s64) s->x * s->x;
    t += (s64) s->y * s->y;
    t += (s64) s->z * s->z;

    (*(vu16 *) REG_DIVCNT)    = DIV_MODE_64_64;
    (*(vu64 *) REG_DIV_NUMER) = 1LL << 56;
    (*(vu64 *) REG_DIV_DENOM) = t;

    (*(vu16 *) REG_SQRTCNT)   = SQRT_MODE_64;
    (*(u64 *) REG_SQRT_PARAM) = t << 2;

    while ((*(vu16 *) REG_SQRTCNT) & MATH_BUSY) {
    }
    sqrt = (s32) (*(vu32 *) REG_SQRT_RESULT);

    while ((*(vu16 *) REG_DIVCNT) & MATH_BUSY) {
    }
    div = (s64) (*(u64 *) REG_DIV_RESULT);

    div *= sqrt;

    d->x = (s32) ((div * s->x + (1LL << 44)) >> 45);
    d->y = (s32) ((div * s->y + (1LL << 44)) >> 45);
    d->z = (s32) ((div * s->z + (1LL << 44)) >> 45);
}

static inline void vec_scale(Vec3 *v, Fx s) {
    Fx x, y, z;

    x    = s;
    v->x = fx_mul_p(v->x, &x);
    y    = s;
    v->y = fx_mul_p(v->y, &y);
    z    = s;
    v->z = fx_mul_p(v->z, &z);
}

static inline void vec_sub3(Vec3 *v, s32 x, s32 y, s32 z) {
    s32 tx = x;
    s32 ty = y;
    s32 tz = z;

    v->x -= tx;
    v->y -= ty;
    v->z -= tz;
}

static inline void vec_add3(Vec3 *v, s32 x, s32 y, s32 z) {
    s32 tx = x;
    s32 ty = y;
    s32 tz = z;

    v->x += tx;
    v->y += ty;
    v->z += tz;
}

static inline Fx fx_mul_r(s32 a, const Fx *b) {
    Fx r;

    r.v = fx_mul_p(a, b);
    return r;
}

static inline Fx fx_mul_m(Fx v, const Fx *m) {
    v.v = (s32) (((s64) m->v * v.v + FX_HALF) >> FX_SHIFT);
    return v;
}

static inline Fx fx_mul_wr(s32 a, const Fx *b) {
    return fx_mul_r(a, b);
}

static inline Fx fx_mul_i(Fx a, Fx b) {
    return fx_mul_wr(a.v, &b);
}

static inline Fx fx_mul_o(Fx a, Fx b) {
    return fx_mul_m(b, &a);
}

void func_02049854(ds_ptr self_va) {
    Self *self = (self_va != 0u) ? DS_PTR(Self, self_va) : NULL;
    Group *g = self->group;
    Entry *e = &g->entries[g->count - 1];
    s32 len;
    Fx t;
    Vec3 d;
    Actor *owner;
    Actor *other;
    u8 kind;
    Fx scale;

    len = vec_dist(&e->body->b, &e->body->a);
    if (len < 0x1e000) {
        return;
    }
    t.v = len - 0x1e000;
    scale = fx_mul_o(fx_make(0.005), fx_mul_i(t, t));

    vec_sub(&d, &e->body->b, &e->body->a);
    if (d.x == 0 && d.y == 0 && d.z == 0) {
        vec_set(&d, DS_ADDR(data_020ff9b4));
    } else {
        vec_normalize(&d, &d);
    }
    vec_scale(&d, scale);
    owner = self->group->owner;
    if (owner->state != 2) {
        return;
    }
    kind = owner->kind;
    if (kind == 0x54) {
        other = self->other;
        other->vel.x -= d.x;
        other->vel.y -= d.y;
        other->vel.z -= d.z;
    } else if (kind == 0x55) {
        vec_sub3(&self->other->vel, d.x - (d.x >> 2), d.y - (d.y >> 2), d.z - (d.z >> 2));
        vec_add3(&owner->vel, d.x >> 2, d.y >> 2, d.z >> 2);
    } else if (kind >= 0x54 && kind <= 0x63) {
        vec_sub3(&self->other->vel, d.x >> 1, d.y >> 1, d.z >> 1);
        vec_add3(&owner->vel, d.x >> 1, d.y >> 1, d.z >> 1);
    } else {
        vec_sub3(&self->other->vel, d.x >> 3, d.y >> 3, d.z >> 3);
        vec_add3(&owner->vel, d.x - (d.x >> 3), d.y - (d.y >> 3), d.z - (d.z >> 3));
    }
}
