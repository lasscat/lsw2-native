/* Converted from lsw2-cpp (func_020357c8) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

enum {
    TARGET_INVALID_FLAGS = 0x802,   /* dead / inactive target flags on f54 */
    STOP_STEER_FLAG      = 0x2,     /* f1e bit: abort steering and call func_02030038 */
    RANGE_100_FX         = 0x64000, /* 100.0 in 20.12 fixed-point */
    DIST_SQ_30_FX        = 0x384000,/* 30.0^2 = 900.0 in 20.12 fixed-point */
    STUCK_TIMER_FRAMES   = 60,
    OPP_ANGLE            = 0x8000,  /* 180 degrees in 16-bit angle units */
    TURN_THRESH_ANG      = 0x6000,  /* 135 degrees in 16-bit angle units */
    CHANCE_IN_BOUNDS     = 50,
    CHANCE_CHASE         = 10
};

typedef struct {
    s32 v;} Fx;

typedef struct {
    s32 x;
    s32 y;
    s32 z;} Vec3;

typedef struct {
    s32 x;
    s32 z;} XZ;

typedef struct {
    u16 v;} Ang;

typedef struct {
    Ang v;
    u8 f2;
    u8 f3;
    u8 f4;
    u8 f5;} Key;

typedef struct {
    s32 pad0;
    Vec3 c;         /* +0x04 */
    Vec3 e;         /* +0x10 */
    u8 kind;        /* +0x1c */} Bounds;

typedef struct {
    u8 pad0[8];
    u32 flags;      /* +0x08 */
    u8 padc[0x78 - 0xc];
    Vec3 f78;       /* +0x78: velocity vector (20.12) */
    u8 pad84[0xb0 - 0x84];
    Vec3 pos;       /* +0xb0 */
    u8 padbc[0xca - 0xbc];
    Ang yaw;        /* +0xca */
    u8 padcc[0x6b0 - 0xcc];
    ds_ptr f6b0; /* +0x6b0 */} Ent;

typedef struct {
    u8 pad0[4];
    ds_ptr f4; /* +0x04: controlled entity */
    u8 pad8[0x1e - 8];
    u8 f1e;         /* +0x1e */
    u8 pad1f[0x54 - 0x1f];
    ds_ptr f54; /* +0x54: target entity */
    u16 f58;        /* +0x58: direction-toggle countdown timer */
    u8 f5a;         /* +0x5a: chase (1) vs retreat (0) toggle */
    u8 f5b;         /* +0x5b: returning to bounds flag */} Obj;

static inline u16 ang_get(Ang a) {
    return a.v;
}

static inline u16 ang_val(const Ang *p) {
    return ang_get(*p);
}

static inline void half_set(Ang *h, u16 v) {
    *(u16 *) h = v;
}

static inline void ang_keep2(u16 step) {
    Ang a;
    half_set(&a, step);
}

static inline void ang_keep2_wrap(u16 step) {
    ang_keep2(step);
}

static inline u16 ang_val_d2(const Ang *p) {
    return ang_val(p);
}

static inline void ang_set_opp(Ang *dst, const Ang *src, u16 step) {
    Ang d;
    Ang r;
    half_set(&r, src->v + step);
    *(u16 *) &d = step;
    ang_keep2_wrap(step);
    dst->v = ang_val(&r);
}

static inline Ang ang_add(u16 base, const Ang *d) {
    Ang a;
    a.v = base + ang_val(d);
    return a;
}

static inline s32 ang_diff(Ang a, Ang b) {
    return (s16) (u16) (a.v - b.v);
}

static inline s32 ang_diff_u16(u16 a, Ang b) {
    return (s16) (u16) (a - b.v);
}

static inline s32 ang_to_check(Ang *dst, Obj *self) {
    Ang a;
    u16 v;
    s32 d;
    func_0201807c(&a, self->f4, &self->f4->f6b0->c, 0);
    v      = ang_get(a);
    d      = ang_diff_u16(v, self->f4->yaw);
    dst->v = v;
    if (d < 0) {
        d = -d;
    }
    return d;
}

static inline s32 ang_set_check_obj_val(Obj *self, Ang *dst, Ang val) {
    s32 d;
    self->f5a = 1;
    self->f58 = STUCK_TIMER_FRAMES;
    d         = ang_diff(val, self->f4->yaw);
    *dst      = val;
    if (d < 0) {
        d = -d;
    }
    return d;
}

static inline s32 ang_set_check_obj(Obj *self, Ang *dst, const Ang *val) {
    return ang_set_check_obj_val(self, dst, *val);
}

static inline s32 fx_val(const Fx *p) {
    s32 r       = 0;
    const Fx *q = p;
    if (q) {
        r = q->v;
    }
    return r;
}

static inline s16 ang_atan2_vec(const Vec3 *d) {
    XZ q;
    ((s32 *) &q)[1] = d->z;
    ((s32 *) &q)[0] = d->x;
    return func_020985d8(d->x, d->z);
}

static inline void vec_sub(Vec3 *v, const Vec3 *a, const Vec3 *b) {
    s32 z = a->z - b->z;
    s32 y = a->y - b->y;
    s32 x = a->x - b->x;
    if (v) {
        v->x = x;
        v->y = y;
        v->z = z;
    }
}

static inline void vec_double(Vec3 *v, const Vec3 *a, const Vec3 *b) {
    s32 z = a->z - b->z;
    s32 y = a->y - b->y;
    s32 x = a->x - b->x;
    if (v) {
        v->x = x << 1;
        v->y = y << 1;
        v->z = z << 1;
    }
}

static inline void vec_add(Vec3 *v, const Vec3 *a, const Vec3 *b) {
    v->x = a->x + b->x;
    v->y = a->y + b->y;
    v->z = a->z + b->z;
}

/*
 * Updates AI steering toward/away from target f54 while keeping entity f4 inside
 * its bounds (f6b0), then blends desired heading and obstacle-avoidance keys
 * and applies movement via func_02030540.
 */
void func_020357c8(ds_ptr self_va) {
    Obj *self = (self_va != 0u) ? DS_PTR(Obj, self_va) : NULL;
    Key steer_keys[2];
    Vec3 target_dir;
    Vec3 reflect_pos;
    Key out_key;
    Fx range;
    s32 dist_sq;
    Fx vel_sq;
    Fx thresh;
    Key key_desired;
    Key key_avoid;
    Key blended_key;
    u8 weights[2];
    Ang target_yaw;
    Ang desired_yaw;
    s32 turn_flag;

    if (self->f54 == NULL || (self->f54->flags & TARGET_INVALID_FLAGS) != 0) {
        func_02034bd0(self, 1);
        func_02034c68(self);
        return;
    }
    func_02034978(self);
    func_020344f0(self, 0);
    if (self->f1e & STOP_STEER_FLAG) {
        func_02030038(self);
        return;
    }
    weights[1] = DS_ADDR(data_020ed284)[5];
    weights[0] = DS_ADDR(data_020ed284)[4];
    func_0202732c(&steer_keys[0]);
    func_0202732c(&steer_keys[1]);
    func_0202732c(&out_key);
    vec_sub(&target_dir, &self->f54->pos, &self->f4->pos);
    turn_flag    = 0;
    target_yaw.v = ang_atan2_vec(&target_dir);

    /* Clear return-to-bounds mode once 2*pos - center re-enters bounds. */
    if (self->f5b != 0) {
        vec_double(&reflect_pos, &self->f4->pos, &self->f4->f6b0->c);
        vec_add(&reflect_pos, &self->f4->f6b0->c, &reflect_pos);
        if (func_020835fc(self->f4->f6b0, &reflect_pos) != 0) {
            self->f5b = 0;
        }
    }
    if (self->f5b != 0 || (self->f4->f6b0 != NULL && func_020835fc(self->f4->f6b0, &self->f4->pos) == 0)) {
        self->f5b = 1;
        if (ang_to_check(&desired_yaw, self) > TURN_THRESH_ANG) {
            if (func_02062b3c(CHANCE_IN_BOUNDS) != 0) {
                turn_flag = 1;
            }
        }
    } else {
        range.v = RANGE_100_FX;
        func_02007f24(&thresh.v, 0.25);
        func_020111c4(&vel_sq.v, &self->f4->f78);
        if (fx_val(&vel_sq) >= thresh.v) {
            self->f58 = STUCK_TIMER_FRAMES;
        }
        self->f58--;
        if (self->f58 == 0) {
            if (self->f5a == 0) {
                self->f5a = 1;
            } else {
                self->f5a = 0;
            }
            self->f58 = STUCK_TIMER_FRAMES;
        }
        dist_sq = 0;
        if (func_0200f5d0(&self->f54->pos, &self->f4->pos, range, &dist_sq) == 0) {
            if (ang_set_check_obj(self, &desired_yaw, &target_yaw) > TURN_THRESH_ANG) {
                if (func_02062b3c(CHANCE_CHASE) != 0) {
                    turn_flag = 1;
                }
            }
        } else if (dist_sq < DIST_SQ_30_FX) {
            ang_set_opp(&desired_yaw, &target_yaw, OPP_ANGLE);
            self->f5a = 0;
            self->f58 = STUCK_TIMER_FRAMES;
        } else if (self->f5a != 0) {
            desired_yaw.v = ang_val_d2(&target_yaw);
        } else {
            ang_set_opp(&desired_yaw, &target_yaw, OPP_ANGLE);
        }
    }
    func_02027470(&key_desired, self->f4, desired_yaw);
    func_02027348(&steer_keys[0], &key_desired);
    func_020278ac(&key_avoid, self->f4);
    func_02027348(&steer_keys[1], &key_avoid);
    func_02027388(&blended_key, steer_keys, weights, 2);
    func_02027348(&out_key, &blended_key);
    func_02030540(self, out_key.f2, ang_add(self->f4->yaw.v, &out_key.v));
    if (out_key.f3 != 0 || turn_flag != 0) {
        func_0202ff38(self);
    }
}
