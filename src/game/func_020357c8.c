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
    s32 v;
} Fx;

typedef struct {
    s32 x;
    s32 y;
    s32 z;
} Vec3;

typedef struct {
    u16 v;
} Ang;

typedef struct {
    Ang v;
    u8 f2;
    u8 f3;
    u8 f4;
    u8 f5;
} Key;

typedef struct {
    s32 pad0;
    Vec3 c;         /* +0x04 */
    Vec3 e;         /* +0x10 */
    u8 kind;        /* +0x1c */
} Bounds;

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
    ds_ptr f6b0;    /* +0x6b0 */
} Ent;

typedef struct {
    u8 pad0[4];
    ds_ptr f4;      /* +0x04: controlled entity */
    u8 pad8[0x1e - 8];
    u8 f1e;         /* +0x1e */
    u8 pad1f[0x54 - 0x1f];
    ds_ptr f54;     /* +0x54: target entity */
    u16 f58;        /* +0x58: direction-toggle countdown timer */
    u8 f5a;         /* +0x5a: chase (1) vs retreat (0) toggle */
    u8 f5b;         /* +0x5b: returning to bounds flag */
} Obj;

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
    Ang r;
    half_set(&r, src->v + step);
    ang_keep2_wrap(step);
    dst->v = ang_val(&r);
}

static inline s32 ang_diff(Ang a, Ang b) {
    return (s16) (u16) (a.v - b.v);
}

static inline s32 ang_diff_u16(u16 a, Ang b) {
    return (s16) (u16) (a - b.v);
}

/* func_0201807c takes DS addresses: output angle, entity va and bounds+4. */
static inline s32 ang_to_check(Ang *dst, ds_ptr f4_va, ds_ptr bounds_va, ds_ptr ang_va) {
    Ang *a = DS_PTR(Ang, ang_va);
    u16 v;
    s32 d;
    func_0201807c((s32) ang_va, (s32) f4_va, bounds_va + 4u, 0);
    v      = a->v;
    d      = ang_diff_u16(v, DS_PTR(Ent, f4_va)->yaw);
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
    d         = ang_diff(val, DS_PTR(Ent, self->f4)->yaw);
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
    ds_ptr mark = ds_stack_mark();
    Obj *self = DS_PTR(Obj, self_va);
    ds_ptr target_va = self->f54;
    ds_ptr f4_va;
    ds_ptr bounds_va;

    ds_ptr keys_va = ds_stack_alloc((u32) sizeof(Key) * 2u);
    ds_ptr desired_key_va = ds_stack_alloc((u32) sizeof(Key));
    ds_ptr avoid_key_va = ds_stack_alloc((u32) sizeof(Key));
    ds_ptr blended_key_va = ds_stack_alloc((u32) sizeof(Key));
    ds_ptr out_key_va = ds_stack_alloc((u32) sizeof(Key));
    Key *out_key = DS_PTR(Key, out_key_va);
    ds_ptr weights_va = ds_stack_alloc(2u);
    u8 *weights = DS_PTR(u8, weights_va);
    ds_ptr target_dir_va = ds_stack_alloc((u32) sizeof(Vec3));
    Vec3 *target_dir = DS_PTR(Vec3, target_dir_va);
    ds_ptr reflect_pos_va = ds_stack_alloc((u32) sizeof(Vec3));
    Vec3 *reflect_pos = DS_PTR(Vec3, reflect_pos_va);
    ds_ptr ang_va = ds_stack_alloc((u32) sizeof(Ang));
    ds_ptr thresh_va = ds_stack_alloc((u32) sizeof(Fx));
    ds_ptr vel_sq_va = ds_stack_alloc((u32) sizeof(Fx));
    Fx *vel_sq = DS_PTR(Fx, vel_sq_va);
    ds_ptr dist_sq_va = ds_stack_alloc((u32) sizeof(s32));

    Fx range;
    s32 dist_sq;
    Ang target_yaw;
    Ang desired_yaw;
    s32 turn_flag;

    if (target_va == 0u || (DS_FIELD_R(u32, target_va, 8u) & TARGET_INVALID_FLAGS) != 0u) {
        func_02034bd0(self_va, 1);
        func_02034c68(self_va);
        ds_stack_restore(mark);
        return;
    }
    func_02034978(self_va);
    func_020344f0(self_va, 0);
    if ((self->f1e & STOP_STEER_FLAG) != 0u) {
        func_02030038(self_va);
        ds_stack_restore(mark);
        return;
    }
    f4_va = self->f4;
    bounds_va = DS_PTR(Ent, f4_va)->f6b0;
    weights[1] = DS_FIELD_R(u8, DS_ADDR(data_020ed284), 5u);
    weights[0] = DS_FIELD_R(u8, DS_ADDR(data_020ed284), 4u);
    func_0202732c(keys_va);
    func_0202732c(keys_va + (u32) sizeof(Key));
    func_0202732c(out_key_va);
    vec_sub(target_dir, DS_FIELD_PTR(Vec3, target_va, 0xb0u), DS_FIELD_PTR(Vec3, f4_va, 0xb0u));
    turn_flag    = 0;
    target_yaw.v = (u16) ang_atan2_vec(target_dir);

    /* Clear return-to-bounds mode once 2*pos - center re-enters bounds. */
    if (self->f5b != 0u) {
        vec_double(reflect_pos, DS_FIELD_PTR(Vec3, f4_va, 0xb0u), DS_FIELD_PTR(Vec3, bounds_va, 4u));
        vec_add(reflect_pos, DS_FIELD_PTR(Vec3, bounds_va, 4u), reflect_pos);
        if (func_020835fc(bounds_va, reflect_pos_va) != 0) {
            self->f5b = 0;
        }
    }
    if (self->f5b != 0u ||
        (bounds_va != 0u && func_020835fc(bounds_va, f4_va + 0xb0u) == 0)) {
        self->f5b = 1;
        if (ang_to_check(&desired_yaw, f4_va, bounds_va, ang_va) > TURN_THRESH_ANG) {
            if (func_02062b3c(CHANCE_IN_BOUNDS) != 0) {
                turn_flag = 1;
            }
        }
    } else {
        range.v = RANGE_100_FX;
        func_02007f24(thresh_va, 0.25);
        func_020111c4(vel_sq_va, f4_va + 0x78u);
        if (fx_val(vel_sq) >= DS_FIELD_R(s32, thresh_va, 0u)) {
            self->f58 = STUCK_TIMER_FRAMES;
        }
        self->f58--;
        if (self->f58 == 0u) {
            if (self->f5a == 0u) {
                self->f5a = 1;
            } else {
                self->f5a = 0;
            }
            self->f58 = STUCK_TIMER_FRAMES;
        }
        DS_FIELD_W(s32, dist_sq_va, 0u, 0);
        if (func_0200f5d0(target_va + 0xb0u, f4_va + 0xb0u, range.v, dist_sq_va) == 0) {
            if (ang_set_check_obj(self, &desired_yaw, &target_yaw) > TURN_THRESH_ANG) {
                if (func_02062b3c(CHANCE_CHASE) != 0) {
                    turn_flag = 1;
                }
            }
        } else {
            dist_sq = DS_FIELD_R(s32, dist_sq_va, 0u);
            if (dist_sq < DIST_SQ_30_FX) {
                ang_set_opp(&desired_yaw, &target_yaw, OPP_ANGLE);
                self->f5a = 0;
                self->f58 = STUCK_TIMER_FRAMES;
            } else if (self->f5a != 0u) {
                desired_yaw.v = ang_val_d2(&target_yaw);
            } else {
                ang_set_opp(&desired_yaw, &target_yaw, OPP_ANGLE);
            }
        }
    }
    func_02027470(desired_key_va, f4_va, desired_yaw.v);
    func_02027348(keys_va, desired_key_va);
    func_020278ac(avoid_key_va, f4_va);
    func_02027348(keys_va + (u32) sizeof(Key), avoid_key_va);
    func_02027388(blended_key_va, keys_va, weights_va, 2u);
    func_02027348(out_key_va, blended_key_va);
    func_02030540(self_va, (u32) out_key->f2,
                  (u16) (DS_PTR(Ent, f4_va)->yaw.v + out_key->v.v));
    if (out_key->f3 != 0u || turn_flag != 0) {
        func_0202ff38(self_va);
    }
    ds_stack_restore(mark);
}
