/* Converted from lsw2-cpp (func_02048294) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct HalfVal {
    u16 v;
} HalfVal;

typedef struct Fx {
    s32 v;
} Fx;

typedef struct Vec3 {
    Fx x;
    Fx y;
    Fx z;
} Vec3;

typedef struct Entity {
    u8 pad0[0x40];
    u8 state;
    u8 pad41[3];
    Vec3 pos;
    u8 pad50[0x10];
    Vec3 vel;
    u8 pad6c[0x44];
    Vec3 goal;
    u8 padbc[0x512];
    u8 path[0xe6];
    HalfVal turn;
} Entity;

typedef struct Follower {
    u8 pad0[0x24];
    Vec3 target;
    u8 pad30[0x15];
    u8 dirty;
} Follower;

typedef struct Obj {
    u8 pad0[4];
    ds_ptr ent;
    u8 pad8[4];
    u8 flags;
    u8 padd[3];
    Vec3 target;
    u8 timer;
    u8 pad1d[3];
    ds_ptr follower;
} Obj;

static inline s32 vec_ne(const Vec3 *a, const Vec3 *b) {
    if (!(a->x.v == b->x.v && a->y.v == b->y.v && a->z.v == b->z.v)) {
        return 1;
    }
    return 0;
}

static inline void vec_set(Vec3 *d, const Vec3 *s) {
    if (d != s) {
        d->x = s->x;
        d->y = s->y;
        d->z = s->z;
    }
}

static inline void ang_init(HalfVal *h, u16 v) {
    h->v = v;
}

static inline void fx_init(Fx *f, s32 v) {
    f->v = v;
}

static inline void ang_set(HalfVal *d, HalfVal v) {
    d->v = v.v;
}

static inline s16 heading(Fx z, Fx x) {
    return func_020985d8(x.v, z.v);
}

static inline s32 fx_get(const Fx *p) {
    return p->v;
}

static inline s32 fx_mul(s32 a, s32 b) {
    return (s32)(((s64)a * b + 0x800) >> 12);
}

static inline HalfVal ang_get(const HalfVal *p) {
    return *p;
}

static inline u16 ang_add_v(const HalfVal *a, HalfVal b) {
    HalfVal r;
    r.v = (u16)(a->v + b.v);
    return ang_get(&r).v;
}

static inline void ang_diff(HalfVal *d, const HalfVal *a, HalfVal b) {
    d->v = (u16)(a->v - b.v);
}

static inline void vec_setv(Vec3 *d, const Vec3 *s) {
    if (d != s) {
        d->x.v = s->x.v;
        d->y.v = s->y.v;
        d->z.v = s->z.v;
    }
}

static inline void vec_mul3(Vec3 *v, Fx a, Fx b, Fx c) {
    v->x.v = fx_mul(v->x.v, a.v);
    v->y.v = fx_mul(v->y.v, b.v);
    v->z.v = fx_mul(v->z.v, c.v);
}

static inline void follow_set(Follower *f, const Vec3 *g) {
    if (vec_ne(&f->target, g) != 0) {
        vec_setv(&f->target, g);
        f->dirty = 1u;
    }
}

/* NDS hardware square-root unit. */
enum {
    SQRT_MODE_64 = 1,
    SQRT_BUSY    = 0x8000
};

/* Length of v in fx 20.12: ds_sqrt(x*x + y*y + z*z), rounded. */
static inline s32 vec_mag(const Vec3 *v) {
    s64 t;
    t = (s64)v->x.v * v->x.v;
    t += (s64)v->y.v * v->y.v;
    t += (s64)v->z.v * v->z.v;
    DS_MMIO_W16(DS_REG_SQRTCNT, SQRT_MODE_64);
    DS_MMIO_W64(DS_REG_SQRT_PARAM, (u64)(t << 2));
    while ((DS_MMIO_R16(DS_REG_SQRTCNT) & SQRT_BUSY) != 0u) {
    }
    return ((s32)DS_MMIO_R32(DS_REG_SQRT_RESULT) + 1) >> 1;
}

static inline void vec_addv(Vec3 *d, const Vec3 *a, const Vec3 *b) {
    d->x.v = a->x.v + b->x.v;
    d->y.v = a->y.v + b->y.v;
    d->z.v = a->z.v + b->z.v;
}

/* fx 20.12 multiply with rounding. */
static inline s32 fm5(s32 a, s32 b) {
    s64 t = b;
    t = (a * t + 0x800) >> 12;
    return (s32)t;
}

/* Angles are 16-bit binary angles (0x10000 per turn). */
enum {
    ANGLE_10_DEG  = 0x71c,
    ANGLE_60_DEG  = 0x2aaa,
    ANGLE_120_DEG = 0x5555
};

enum {
    TIMER_START = 8,
    LEN_LIMIT   = 0x40
};

/*
 * Per-frame update: refreshes self->target from the entity position (or counts
 * self->timer down and sets flags bit 0 when it runs out), passes the entity goal
 * to the follower, then turns the entity: if the length from func_020111c4 is
 * at least LEN_LIMIT it faces self->target and bends up to +-60 degrees toward
 * the path angle (if within 120 degrees). Finally adds 0.2 along the heading to
 * vel and caps |vel| at 1.25.
 */
void func_02048294(ds_ptr self_va) {
    Obj *self = (self_va != 0u) ? DS_PTR(Obj, self_va) : NULL;
    ds_ptr sp_mark;
    ds_ptr flat_va;
    ds_ptr m_va;
    ds_ptr a_va;
    ds_ptr b_va;
    ds_ptr fx_va;
    Fx s;
    Fx hz;
    Fx hx;
    HalfVal a;
    HalfVal diff;
    HalfVal b1;
    HalfVal step1;
    HalfVal dir;
    HalfVal b2;
    HalfVal lo;
    HalfVal hi;
    HalfVal step2;
    s32 len;
    Entity *e;

    e = DS_PTR(Entity, self->ent);
    if (e->state != 0u && func_0204fa30(self->ent + 0x40u) == 3u) {
        vec_set(&self->target, &e->pos);
        self->timer = TIMER_START;
    } else if (e->state != 0u || --self->timer == 0u) {
        self->flags |= 1u;
        return;
    }

    if (self->follower != 0u) {
        follow_set(DS_PTR(Follower, self->follower), &e->goal);
    }

    sp_mark = ds_stack_mark();
    flat_va = ds_stack_alloc(12u);
    m_va = ds_stack_alloc(4u);
    a_va = ds_stack_alloc(4u);
    b_va = ds_stack_alloc(4u);
    fx_va = ds_stack_alloc(4u);

    func_0200d6d0((s32)flat_va, (s32)(self->ent + 0x44u), 0);
    func_020111c4(m_va, flat_va);
    if (DS_FIELD_R(s32, m_va, 0u) < LEN_LIMIT) {
        if (func_0204a590(self->ent + 0x5ceu, a_va) != 0u) {
            a.v = DS_FIELD_R(u16, a_va, 0u);
            func_0204a5bc(b_va, self->ent + 0x5ceu);
            b1.v = DS_FIELD_R(u16, b_va, 0u);
            a.v = ang_add_v(&a, b1);
            ang_init(&step1, ANGLE_10_DEG);
            func_02018210(self->ent, a.v, step1.v);
        }
    } else {
        hz = self->target.z;
        hx = self->target.x;
        ang_init(&dir, (u16)heading(hz, hx));
        ang_set(&e->turn, dir);
        if (func_0204a590(self->ent + 0x5ceu, a_va) != 0u) {
            a.v = DS_FIELD_R(u16, a_va, 0u);
            func_0204a5bc(b_va, self->ent + 0x5ceu);
            b2.v = DS_FIELD_R(u16, b_va, 0u);
            a.v = ang_add_v(&a, b2);
            e = DS_PTR(Entity, self->ent);
            ang_diff(&diff, &a, e->turn);
            if (((s16)diff.v < 0 ? -(s16)diff.v : (s16)diff.v) < ANGLE_120_DEG) {
                if ((s16)diff.v < -ANGLE_60_DEG) {
                    ang_init(&lo, (u16)(-ANGLE_60_DEG));
                    ang_set(&diff, lo);
                } else if ((s16)diff.v > ANGLE_60_DEG) {
                    ang_init(&hi, ANGLE_60_DEG);
                    ang_set(&diff, hi);
                }
                e->turn.v = ang_add_v(&e->turn, diff);
            }
        }
        ang_init(&step2, ANGLE_10_DEG);
        func_02018210(self->ent, e->turn.v, step2.v);
    }

    func_02007f24(fx_va, 0.2);
    {
        /* d = spd along the heading (sin, cos table) in the xz plane. */
        Vec3 d;
        s32 spd_v = DS_FIELD_R(s32, fx_va, 0u);
        s32 sn = DS_PTR(const s16, DS_ADDR(data_020f88c4))[(e->turn.v >> 4) * 2];
        s32 cs = DS_PTR(const s16, DS_ADDR(data_020f88c4))[(e->turn.v >> 4) * 2 + 1];
        d.x.v = fm5(spd_v, sn);
        d.y.v = 0;
        d.z.v = fm5(spd_v, cs);
        e = DS_PTR(Entity, self->ent);
        vec_addv(&e->vel, &e->vel, &d);
    }
    len = vec_mag(&e->vel);
    func_02007f24(fx_va, 1.25);
    if (fx_get(DS_PTR(Fx, fx_va)) > len) {
        ds_stack_restore(sp_mark);
        return;
    }
    func_02007f24(fx_va, 1.25);
    fx_init(&s, FX_Div(DS_FIELD_R(s32, fx_va, 0u), len));
    e = DS_PTR(Entity, self->ent);
    vec_mul3(&e->vel, s, s, s);
    ds_stack_restore(sp_mark);
}
