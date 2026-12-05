/* Converted from lsw2-cpp (func_020a3c80) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Add a scaled Q12 delta to a vector and clamp its length, or shrink the vector when the delta is zero.
 *
 * With a nonzero delta: *v += delta * amount (Q12 multiply). If the new length reaches limit, *v is
 * replaced by its own direction scaled to exactly limit (a zero vector stays zero).
 * With a zero delta: the length of *v is reduced by amount. If that would go negative, *v becomes the
 * zero vector; otherwise *v keeps its direction at the shorter length.
 *
 * Lengths use the hardware square-root unit; unit vectors use the divider and square-root units together.
 * arg0 is not used. */
enum {
    FX_SHIFT = 12,
    FX_HALF  = 0x800
};

typedef struct {
    s32 x;
    s32 y;
    s32 z;
} Vec3;

/* One-word Q12 value passed by value: the copies through it reproduce the target's stack temporaries. */
typedef struct {
    s32 v;
} Fx;

static inline s32 fx_mul(s32 a, s32 b) {
    return (s32)(((s64)a * b + FX_HALF) >> FX_SHIFT);
}

static inline Vec3 *vec_init(Vec3 *v, s32 x, s32 y, s32 z) {
    v->x = x;
    v->y = y;
    v->z = z;
    return v;
}

static inline void vec_add(Vec3 *d, const Vec3 *a, const Vec3 *b) {
    d->x = a->x + b->x;
    d->y = a->y + b->y;
    d->z = a->z + b->z;
}

static inline void vec_set(Vec3 *d, const Vec3 *s) {
    if (d != s) {
        d->x = s->x;
        d->y = s->y;
        d->z = s->z;
    }
}

static inline s32 vec_ne(const Vec3 *a, const Vec3 *b) {
    return a->x != b->x || a->y != b->y || a->z != b->z;
}

/* Rounded length: ds_hw_sqrt64(4 * |v|^2) = 2|v|, then (r + 1) >> 1. */
static inline s32 vec_mag(const Vec3 *v) {
    s64 t = (s64)v->x * v->x;
    t += (s64)v->y * v->y;
    t += (s64)v->z * v->z;
    return (s32)((u32)(s32)ds_hw_sqrt64((u64)t << 2) + 1u) >> 1;
}

/* d = s / |s| as a Q12 unit vector: (2^56 / |s|^2) * sqrt(4|s|^2) * s / 2^45, rounded.
 * Callers handle the zero vector first. */
static inline void vec_normalize(Vec3 *d, const Vec3 *s) {
    s64 t = (s64)s->x * s->x;
    s64 div, scaled;
    s32 sqrt;

    t += (s64)s->y * s->y;
    t += (s64)s->z * s->z;
    div = ds_hw_div64(1LL << 56, (s64)t);
    sqrt = (s32)ds_hw_sqrt64((u64)t << 2);
    scaled = div * (s64)sqrt;
    d->x = (s32)((scaled * s->x + (1LL << 44)) >> 45);
    d->y = (s32)((scaled * s->y + (1LL << 44)) >> 45);
    d->z = (s32)((scaled * s->z + (1LL << 44)) >> 45);
}

static inline s32 fx_mul_p(s32 a, const Fx *b) {
    return (s32)(((s64)a * b->v + FX_HALF) >> FX_SHIFT);
}

/* Set *v to length (len - amount) along its own direction; zero it if that length is negative. */
static inline void vec_shorten(Vec3 *v, Fx len, s32 amount, const Vec3 *zero) {
    Fx newLen;
    Fx x, y, z;

    newLen.v = len.v - amount;
    if (newLen.v < 0) {
        vec_set(v, zero);
        return;
    }
    if (v->x == 0 && v->y == 0 && v->z == 0) {
        vec_set(v, zero);
    } else {
        vec_normalize(v, v);
    }
    x = newLen;
    v->x = fx_mul_p(v->x, &x);
    y = newLen;
    v->y = fx_mul_p(v->y, &y);
    z = newLen;
    v->z = fx_mul_p(v->z, &z);
}

void func_020a3c80(ds_ptr arg0, ds_ptr v_va, ds_vec3 delta, s32 amount, s32 limit) {
    Vec3 *v = DS_PTR(Vec3, v_va);
    const Vec3 *zero = DS_PTR(Vec3, DS_ADDR(data_020ff9b4));
    Vec3 dvec;
    (void)arg0;

    dvec.x = delta.x;
    dvec.y = delta.y;
    dvec.z = delta.z;
    if (vec_ne(&dvec, zero)) {
        Vec3 scaled;

        vec_add(v, v, vec_init(&scaled, fx_mul(delta.x, amount),
                                       fx_mul(delta.y, amount),
                                       fx_mul(delta.z, amount)));
        if (vec_mag(v) >= limit) {
            Vec3 unit;
            Vec3 clamped;
            s32 x, y, z;

            /* The zero test reads the copied component values, not the stored copy. */
            unit.x = x = v->x;
            unit.y = y = v->y;
            unit.z = z = v->z;
            if (x == 0 && y == 0 && z == 0) {
                vec_set(&unit, zero);
            } else {
                vec_normalize(&unit, &unit);
            }
            clamped.x = fx_mul(unit.x, limit);
            clamped.y = fx_mul(unit.y, limit);
            clamped.z = fx_mul(unit.z, limit);
            vec_set(v, &clamped);
        }
    } else {
        Fx len;
        len.v = vec_mag(v);
        vec_shorten(v, len, amount, zero);
    }
}
