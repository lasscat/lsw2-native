/* Converted from lsw2-cpp (func_020344f0) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct Vec3 {
    s32 x, y, z;
} Vec3;

/* Binary angle: 0x10000 is a full turn. */
typedef struct Angle {
    u16 value;
} Angle;

typedef struct Fx {
    s32 v;
} Fx;

/* Stack frame of func_020344f0 in its original slot order. m is the 0x48-byte
 * transform record filled by func_020accac (translation +0x24, scale +0x30,
 * rotation +0x3c). */
typedef struct Q {
    Fx qx;
    Fx qz;
    u16 rot[3];
    Vec3 scl;
    Vec3 dir;
    Vec3 pos;
    Vec3 zero;
    u8 m[0x48];
} Q;

/* Lowered decl-only C++ vtable class Effect to DS_VCALL */

typedef struct Actor {
    u8 pad0[8];
    u32 f8;
    u8 padc[0x24];
    ds_ptr f30;
    u8 pad34[0x7c];
    Vec3 pos;
    u8 padbc[0xe];
    Angle yaw;
} Actor;

typedef struct Obj {
    u8 pad0[4];
    ds_ptr f4;
    u8 pad8[0x17];
    u8 f1f;
    u8 pad20[0x11];
    u8 f31;
    u8 f32;
    u8 f33;
    u8 pad34[0x12];
    Angle f46;
    ds_ptr f48;
    ds_ptr f4c;
    ds_ptr f50;
} Obj;

static inline Angle angle_make(u16 v) {
    Angle a;
    a.value = v;
    return a;
}

static inline void vec_sub(Vec3 *o, const Vec3 *a, const Vec3 *b) {
    s32 z = a->z - b->z;
    s32 y = a->y - b->y;
    s32 x = a->x - b->x;
    o->x = x;
    o->y = y;
    o->z = z;
}

static inline void vec_set(Vec3 *d, const Vec3 *s) {
    if (d != s) {
        d->x = s->x;
        d->y = s->y;
        d->z = s->z;
    }
}

static inline void set_f46(Obj *o, Angle v) {
    o->f46 = v;
}

enum {
    TARGET_MASK        = 3,
    TARGET_RADIUS      = 100,
    ELEVATION_LIMIT_60 = 0x2aaa,
    YAW_LIMIT_30_DEG   = 0x1555,
    FX32_ONE           = 0x1000,
    SPAWN_SIZE         = 0x1bc
};

/* Heading (func_020985d8 on x, z) of a horizontal offset. */
static inline Angle Atan2(Fx z, Fx x) {
    return angle_make((u16)func_020985d8(x.v, z.v));
}

/* |a - b| as a signed 16-bit angle difference, below limit. */
static inline bool Within(Angle a, Angle b, Angle limit) {
    s32 d = (s16)(u16)(a.value - b.value);
    if (d < 0) {
        d = -d;
    }
    return (u16)d < limit.value;
}

/* 1 when bit 31 of the flags word is clear, else 0. */
static inline s32 sign_clear_flag(u32 f) {
    s32 r = 1;
    if ((f & 0x80000000u) != 0u) {
        r = 0;
    }
    return r;
}

/*
 * Per-tick update of a controller (self->f4 is its actor, as in func_0203180c).
 * f32 counts down each tick; when it is already 0, f31 is reset to 3. f1f is
 * a delay: while nonzero it is decremented and nothing else happens.
 * Once the delay has run out:
 *  - f33 == 0: with a 1-in-31 chance (func_02062ae4(30) returns 0..30)
 *    func_0202fbbc(self, 0, -1) is called, the delay set to 16 and 1 returned.
 *  - otherwise func_0203180c picks the nearest actor of kind mask 3 within
 *    radius 100 (yaw cone of its own, elevation within 60 degrees of level).
 *    If its horizontal heading from the controller's actor is within 30
 *    degrees of that actor's yaw, then with chance (func_02062ae4(100) <
 *    chance) a 0x1bc-byte object is allocated (func_0205e80c), constructed by
 *    func_0200ff50 at the actor's position (or at f30's position when f30 is
 *    set) with unit scale, stored in f4c and its slot-0x24 virtual called;
 *    f48 keeps the target, f50 gets func_020b95bc(8, actor), f46 is cleared.
 *    Without that chance func_0202fbbc(self, target, -1) is called and 1
 *    returned. Either way f32 restarts at 50 and f31 counts one use: the
 *    delay becomes 16, or 90 (f31 back to 3) after the last one.
 * Returns 1 when func_0202fbbc was called, else 0.
 */
s32 func_020344f0(ds_ptr self_va, u32 chance) {
    Obj *self = DS_PTR(Obj, self_va);
    s32 ret = 0;
    u8 c;

    if (self->f32 == 0u) {
        self->f31 = 3u;
    } else {
        self->f32 = (u8)(self->f32 - 1u);
    }
    c = self->f1f;
    if (c == 0u) {
        if (self->f33 == 0u) {
            if (func_02062ae4(30) == 0u) {
                func_0202fbbc(self_va, 0, -1);
                self->f1f = 16u;
                ret = 1;
            }
        } else {
            ds_ptr sp_mark = ds_stack_mark();
            ds_ptr q_va = ds_stack_alloc((u32)sizeof(Q));
            Q *q = DS_PTR(Q, q_va);
            ds_ptr target_va = func_0203180c(self_va, TARGET_MASK, TARGET_RADIUS, 1, 0,
                                             ELEVATION_LIMIT_60);
            Angle ang;

            q->zero.x = 0;
            q->zero.y = 0;
            q->zero.z = 0;
            if (target_va != 0u) {
                Actor *target = DS_PTR(Actor, target_va);
                Actor *me = DS_PTR(Actor, self->f4);
                /* Offset from the controller's actor to the target. */
                vec_sub(&q->dir, &target->pos, &me->pos);
                vec_set(&q->zero, &q->dir);
                q->qz.v = q->zero.z;
                q->qx.v = q->zero.x;
                ang = Atan2(q->qz, q->qx);
                if (Within(ang, me->yaw, angle_make(YAW_LIMIT_30_DEG))) {
                    if (chance != 0u && func_02062ae4(100) < chance) {
                        ds_ptr p_va = me->f30;
                        ds_ptr spawned;
                        q->pos.x = me->pos.x;
                        q->pos.y = me->pos.y;
                        q->pos.z = me->pos.z;
                        if (p_va != 0u) {
                            vec_set(&q->pos, DS_FIELD_PTR(Vec3, p_va, 4u));
                        }
                        self->f48 = target_va;
                        spawned = func_0205e80c(SPAWN_SIZE, 3u, 4);
                        if (spawned != 0u) {
                            q->rot[0] = 0u;
                            q->rot[1] = 0u;
                            q->rot[2] = 0u;
                            q->scl.x = FX32_ONE;
                            q->scl.y = FX32_ONE;
                            q->scl.z = FX32_ONE;
                            func_020accac(q_va + (u32)offsetof(Q, m),
                                          q_va + (u32)offsetof(Q, pos),
                                          q_va + (u32)offsetof(Q, rot),
                                          q_va + (u32)offsetof(Q, scl));
                            spawned = func_0200ff50(spawned, 8, 0x215, sign_clear_flag(me->f8),
                                                    (s32)(q_va + (u32)offsetof(Q, m)));
                        }
                        self->f4c = spawned;
                        DS_VCALL(self->f4c, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32),
                                 self->f4c, 0, 0, 1, 0);
                        self->f50 = func_020b95bc(8u, self->f4);
                        set_f46(self, angle_make(0u));
                    } else {
                        func_0202fbbc(self_va, (s32)target_va, -1);
                        ret = 1;
                    }
                    self->f32 = 50u;
                    self->f31 = (u8)(self->f31 - 1u);
                    if (self->f31 != 0u) {
                        self->f1f = 16u;
                    } else {
                        self->f31 = 3u;
                        self->f1f = 90u;
                    }
                }
            }
            ds_stack_restore(sp_mark);
        }
    } else {
        self->f1f = (u8)(c - 1u);
    }
    return ret;
}
