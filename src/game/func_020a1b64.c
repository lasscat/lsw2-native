/* Converted from lsw2-cpp (func_020a1b64) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct {
    s32 x;
    s32 y;
    s32 z;} Vec3;

typedef struct {
    u16 v;} Ang;

typedef struct {
    s32 v;} Fx;

typedef struct {
    u8 pad0[0x28];
    Vec3 pos;      /* +0x28 */
    u8 pad1[0x49 - 0x34];
    u8 pos_dirty;  /* +0x49 */
    u8 pad2[0x264 - 0x4a];
    Vec3 offset;   /* +0x264 */
    Ang end;       /* +0x270: goal angle (set by func_020a2064) */
    Ang cur;       /* +0x272: current Y-rotation angle (0x10000 = 360 deg) */
    Ang speed;     /* +0x274: current angular step per update */
    Ang midpoint;  /* +0x276: halfway angle between start and end (set by func_020a2064) */
    s8 dir;        /* +0x278: rotation direction (+1, -1, or 0 when idle) */
    u8 pad279;
    Ang max_speed; /* +0x27a: per-update angular step cap */
    Fx accel;      /* +0x27c: 20.12 fixed-point speed multiplier/divisor */} Obj;

/* 20.12 fixed-point rounding and interleaved {sin, cos} table shift. */
enum {
    FX_SHIFT        = 12,
    FX_HALF         = 0x800,
    ANG_TABLE_SHIFT = 4
};

/* Interleaved {sin, cos} s16 pairs in 20.12 format, one pair per 16 angle units. */
static inline void vec_set(Vec3 *d, const Vec3 *s) {
    if (d != s) {
        d->x = s->x;
        d->y = s->y;
        d->z = s->z;
    }
}

static inline int vec_ne(const Vec3 *a, const Vec3 *b) {
    if (a->x != b->x || a->y != b->y || a->z != b->z) {
        return 1;
    }
    return 0;
}

static inline u16 ang_from_deg(s32 deg) {
    return (u16) (deg * 0x10000 / 360);
}

static inline int ang_lt(const Ang *a, Ang b) {
    return a->v < b.v;
}

static inline int ang_gt(const Ang *a, Ang b) {
    return a->v > b.v;
}

static inline int ang_eq(const Ang *a, Ang b) {
    return (s32) a->v == (s32) b.v;
}

static inline s32 fx_mul(s32 a, s32 b) {
    return (s32) (((s64) a * b + FX_HALF) >> FX_SHIFT);
}

static inline void ang_set(Ang *d, Ang s) {
    d->v = s.v;
}

static inline Ang ang_mul(const Ang *a, Fx f) {
    {
        Ang r;
        r.v = fx_mul(a->v, f.v);
        return r;
    }
}

static inline Ang ang_div(const Ang *a, Fx f) {
    {
        Ang r;
        r.v = FX_Div(a->v, f.v);
        return r;
    }
}

static inline u16 ang_val(Ang a) {
    return a.v;
}

static inline Ang ang_add(const Ang *a, u16 d) {
    {
        Ang r;
        r.v = a->v + d;
        return r;
    }
}

static inline Ang ang_sub(const Ang *a, u16 d) {
    {
        Ang r;
        r.v = a->v - d;
        return r;
    }
}

static inline int ang_sgt(const Ang *a, const Ang *b) {
    return (s16) a->v > (s16) b->v;
}

/* Rotate offset (ox, oy, oz) about the Y axis by ang and add it to *base. */
static inline void vec_roty_add(Vec3 *out, const Vec3 *base, s32 ox, s32 oy, s32 oz, const Ang *ang) {
    s32 s, c, zs, xc, by, bx, bz;
    s64 t;
    by = base->y;
    s  = DS_FIELD_R(s16, DS_ADDR(data_020f88c4), (u32) ((ang->v >> ANG_TABLE_SHIFT) * 2) * 2);
    c  = DS_FIELD_R(s16, DS_ADDR(data_020f88c4), (u32) ((ang->v >> ANG_TABLE_SHIFT) * 2 + 1) * 2);
    t  = ((s64) oz * s + FX_HALF) >> FX_SHIFT;
    zs = (s32) t;
    xc = (s32) (((s64) ox * c + FX_HALF) >> FX_SHIFT);
    t  = ((s64) ox * s + FX_HALF) >> FX_SHIFT;
    t  = (s32) (((s64) oz * c + FX_HALF) >> FX_SHIFT) - (s32) t;
    bz = base->z;
    bz += (s32) t;
    by += oy;
    bx = base->x;
    xc += zs;
    bx += xc;
    out->x = bx;
    out->y = by;
    out->z = bz;
}

/*
 * Advances the Y-axis orbit rotation of obj towards obj->end (configured by
 * func_020a2064 with midpoint and direction +1/-1), then places obj->pos at
 * *base + rotY(obj->offset, obj->cur).
 *
 * While obj->dir != 0:
 * - Before reaching obj->midpoint, obj->speed accelerates from 1 deg (0xb6)
 *   by multiplying by obj->accel (20.12 fixed point).
 * - At or past obj->midpoint, obj->speed decelerates via FX_Div by obj->accel
 *   and snaps to 0 once below 1 deg (ending the turn at obj->end).
 * - Each step is clamped to obj->max_speed, added/subtracted on obj->cur, and
 *   clamped to obj->end (clearing obj->dir and obj->speed on arrival).
 *
 * When the rotated position differs from obj->pos, copies it into obj->pos and
 * sets obj->pos_dirty, then notifies func_020a9634(obj, &obj->pos).
 */
void func_020a1b64(ds_ptr obj_va, ds_ptr base) {
    Obj *obj = (obj_va != 0u) ? DS_PTR(Obj, obj_va) : NULL;
    s32 ox = obj->offset.x;
    s32 oy = obj->offset.y;
    s32 oz = obj->offset.z;
    Vec3 np;

    if (obj->dir > 0) {
        if (ang_lt(&obj->cur, obj->midpoint)) {
            if (ang_eq(&obj->speed, (Ang) {ang_from_deg(0)})) {
                ang_set(&obj->speed, (Ang) {ang_from_deg(1)});
            } else {
                ang_set(&obj->speed, ang_mul(&obj->speed, obj->accel));
            }
            {
                Ang step = obj->speed;
                if (ang_gt(&step, obj->max_speed)) {
                    ang_set(&step, obj->max_speed);
                }
                ang_set(&obj->cur, ang_add(&obj->cur, ang_val(step)));
            }
            if (ang_sgt(&obj->cur, &obj->end)) {
                ang_set(&obj->cur, obj->end);
                obj->dir = 0;
                ang_set(&obj->speed, (Ang) {ang_from_deg(0)});
            }
        } else {
            ang_set(&obj->speed, ang_div(&obj->speed, obj->accel));
            if (ang_lt(&obj->speed, (Ang) {ang_from_deg(1)})) {
                ang_set(&obj->speed, (Ang) {ang_from_deg(0)});
            }
            {
                Ang step = obj->speed;
                if (ang_gt(&step, obj->max_speed)) {
                    ang_set(&step, obj->max_speed);
                }
                if (ang_eq(&obj->speed, (Ang) {ang_from_deg(0)})) {
                    ang_set(&obj->cur, obj->end);
                    obj->dir = 0;
                } else {
                    ang_set(&obj->cur, ang_add(&obj->cur, ang_val(step)));
                    if (ang_sgt(&obj->cur, &obj->end)) {
                        ang_set(&obj->cur, obj->end);
                        obj->dir = 0;
                        ang_set(&obj->speed, (Ang) {ang_from_deg(0)});
                    }
                }
            }
        }
    } else if (obj->dir < 0) {
        if (ang_gt(&obj->cur, obj->midpoint)) {
            if (ang_eq(&obj->speed, (Ang) {ang_from_deg(0)})) {
                ang_set(&obj->speed, (Ang) {ang_from_deg(1)});
            } else {
                ang_set(&obj->speed, ang_mul(&obj->speed, obj->accel));
            }
            {
                Ang step = obj->speed;
                if (ang_gt(&step, obj->max_speed)) {
                    ang_set(&step, obj->max_speed);
                }
                ang_set(&obj->cur, ang_sub(&obj->cur, ang_val(step)));
            }
            if (ang_sgt(&obj->end, &obj->cur)) {
                ang_set(&obj->cur, obj->end);
                obj->dir = 0;
                ang_set(&obj->speed, (Ang) {ang_from_deg(0)});
            }
        } else {
            ang_set(&obj->speed, ang_div(&obj->speed, obj->accel));
            if (ang_lt(&obj->speed, (Ang) {ang_from_deg(1)})) {
                ang_set(&obj->speed, (Ang) {ang_from_deg(0)});
            }
            {
                Ang step = obj->speed;
                if (ang_gt(&step, obj->max_speed)) {
                    ang_set(&step, obj->max_speed);
                }
                if (ang_eq(&obj->speed, (Ang) {ang_from_deg(0)})) {
                    ang_set(&obj->cur, obj->end);
                    obj->dir = 0;
                } else {
                    ang_set(&obj->cur, ang_sub(&obj->cur, ang_val(step)));
                    if (ang_sgt(&obj->end, &obj->cur)) {
                        ang_set(&obj->cur, obj->end);
                        obj->dir = 0;
                        ang_set(&obj->speed, (Ang) {ang_from_deg(0)});
                    }
                }
            }
        }
    }
    vec_roty_add(&np, DS_PTR(Vec3, base), ox, oy, oz, &obj->cur);
    if (vec_ne(&obj->pos, &np)) {
        vec_set(&obj->pos, &np);
        obj->pos_dirty = 1;
    }
    func_020a9634(obj_va, (ds_ptr) ((u32) obj_va + 0x28));
}
