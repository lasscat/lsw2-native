/* Converted from lsw2-cpp (func_020a5d88) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct {
    s32 x, y, z;
} Vec3;

typedef struct {
    s32 v;
} Fx;

/* 20.12 fixed point */
enum {
    FX_SHIFT = 12,
    FX_ONE   = 0x1000,
    FX_HALF  = 0x800
};

/* NDS ARM9 divider / square-root unit */
enum {
    DIVSQRT_BUSY = 0x8000
};

static inline s32 fx_mul_p(s32 a, const Fx *b) {
    return (s32) (((s64) a * b->v + FX_HALF) >> FX_SHIFT);
}

static inline s32 fx_mul_v(s32 a, Fx b) {
    Fx t;

    t = b;
    return fx_mul_p(a, &t);
}

static inline void vec_set(Vec3 *d, const Vec3 *s) {
    if (d != s) {
        d->x = s->x;
        d->y = s->y;
        d->z = s->z;
    }
}

static inline s32 sqrt_len(s64 t) {
    DS_MMIO_W16(DS_REG_SQRTCNT, 1);
    DS_MMIO_W32(DS_REG_SQRT_PARAM, (u32) ((u64) t << 2));
    DS_MMIO_W32(DS_REG_SQRT_PARAM + 4u, (u32) (((u64) t << 2) >> 32));
    while ((DS_MMIO_R16(DS_REG_SQRTCNT) & DIVSQRT_BUSY) != 0) {
    }
    return (s32) (DS_MMIO_R32(DS_REG_SQRT_RESULT) + 1u) >> 1;
}

static inline s32 vec_mag(const Vec3 *v) {
    s64 t = (s64) v->x * v->x;

    t += (s64) v->y * v->y;
    t += (s64) v->z * v->z;
    return sqrt_len(t);
}

static inline s32 vec_dist(const Vec3 *p, const Vec3 *q) {
    s32 dx = p->x - q->x;
    s32 dy = p->y - q->y;
    s32 dz = p->z - q->z;
    s64 t  = (s64) dz * dz;

    t += (s64) dx * dx + (s64) dy * dy;
    return sqrt_len(t);
}

static inline void vec_normalize(Vec3 *d, const Vec3 *s) {
    s64 t;
    s32 sqrt_val;
    s64 div;
    u32 div_lo;
    u32 div_hi;

    t = (s64) s->x * s->x;
    t += (s64) s->y * s->y;
    t += (s64) s->z * s->z;

    DS_MMIO_W16(DS_REG_DIVCNT, 2);
    DS_MMIO_W32(DS_REG_DIV_NUMER, (u32) (1ULL << 56));
    DS_MMIO_W32(DS_REG_DIV_NUMER + 4u, (u32) ((1ULL << 56) >> 32));
    DS_MMIO_W32(DS_REG_DIV_DENOM, (u32) t);
    DS_MMIO_W32(DS_REG_DIV_DENOM + 4u, (u32) ((u64) t >> 32));

    DS_MMIO_W16(DS_REG_SQRTCNT, 1);
    DS_MMIO_W32(DS_REG_SQRT_PARAM, (u32) ((u64) t << 2));
    DS_MMIO_W32(DS_REG_SQRT_PARAM + 4u, (u32) (((u64) t << 2) >> 32));

    while ((DS_MMIO_R16(DS_REG_SQRTCNT) & DIVSQRT_BUSY) != 0) {
    }
    sqrt_val = (s32) DS_MMIO_R32(DS_REG_SQRT_RESULT);

    while ((DS_MMIO_R16(DS_REG_DIVCNT) & DIVSQRT_BUSY) != 0) {
    }
    div_lo = DS_MMIO_R32(DS_REG_DIV_RESULT);
    div_hi = DS_MMIO_R32(DS_REG_DIV_RESULT + 4u);
    div = (s64) ((u64) div_lo | ((u64) div_hi << 32));

    div *= sqrt_val;

    d->x = (s32) ((div * s->x + (1LL << 44)) >> 45);
    d->y = (s32) ((div * s->y + (1LL << 44)) >> 45);
    d->z = (s32) ((div * s->z + (1LL << 44)) >> 45);
}

static inline void vec_sub(Vec3 *d, const Vec3 *a, const Vec3 *b) {
    s32 z = a->z - b->z;
    s32 y = a->y - b->y;
    s32 x = a->x - b->x;
    d->x  = x;
    d->y  = y;
    d->z  = z;
}

/* d = unit(d) * len */
static inline void vec_set_len(Vec3 *d, Fx len) {
    Fx tx, ty, tz;

    if (d->x == 0 && d->y == 0 && d->z == 0) {
        vec_set(d, DS_PTR(Vec3, DS_ADDR(data_020ff9b4)));
    } else {
        vec_normalize(d, d);
    }
    tx   = len;
    d->x = fx_mul_p(d->x, &tx);
    ty   = len;
    d->y = fx_mul_p(d->y, &ty);
    tz   = len;
    d->z = fx_mul_p(d->z, &tz);
}

/*
 * Moves pos along the node path by the signed step at self+0x374.
 * step > 0: toward a; while the leg to a is shorter than step, pos jumps to a,
 * the u8 indices at 0x295/0x296 count down (clamped to count - 1) and
 * func_020a6bb4 refreshes a, b and dir.
 * step <= 0: the same toward b with -step, indices counting up (wrapping to 0).
 * When the 0x295 index is at its end and the 0x241 byte is 0, *out and *moving
 * are cleared and pos is set from the leftover length along b - a.
 * Otherwise *out comes from func_020a6a9c.
 * t1 and t3 are reused for several values (t1: dist to a, its leftover,
 * the overshoot, the negated step; t3: -1.0, then dist to b).
 */
void func_020a5d88(ds_ptr self, ds_ptr list, ds_ptr pos, ds_ptr moving_va, ds_ptr a_va, ds_ptr b_va, ds_ptr out_va, ds_ptr dir) {
    u8 *moving = (moving_va != 0u) ? DS_PTR(u8, moving_va) : NULL;
    Vec3 *a = (a_va != 0u) ? DS_PTR(Vec3, a_va) : NULL;
    Vec3 *b = (b_va != 0u) ? DS_PTR(Vec3, b_va) : NULL;
    s32 *out = (out_va != 0u) ? DS_PTR(s32, out_va) : NULL;
    Vec3 d_fwd1;
    Vec3 d_end1;
    Vec3 d_fwd2;
    Vec3 d_end2;
    Vec3 e_end1;
    Vec3 e_end2;
    Fx step;
    Fx t1;
    Fx rem_b;
    Fx t3;

    step = DS_FIELD_R(Fx, self, 0x374);
    t1.v = vec_dist(DS_PTR(Vec3, pos), a);
    if (step.v > 0) {
        while (step.v > 0) {
            if (t1.v >= step.v) {
                { /* FAKE: block temp for t1.v -= step.v; stops the D1/F1 stack-slot join */
                    s32 rem_a = t1.v;

                    rem_a -= step.v;
                    t1.v = rem_a;
                }
                vec_sub(&d_fwd1, DS_PTR(Vec3, pos), a);
                vec_set_len(&d_fwd1, t1);
                d_fwd1.x += a->x;
                d_fwd1.y += a->y;
                d_fwd1.z += a->z;
                vec_set(DS_PTR(Vec3, pos), &d_fwd1);
                break;
            }
            if (DS_FIELD_R(u8, self, 0x295) != 0 || DS_FIELD_R(u8, self, 0x241) != 0) {
                step.v -= t1.v;
                vec_set(DS_PTR(Vec3, pos), a);
                DS_FIELD_R(u8, self, 0x295)--;
                DS_FIELD_R(u8, self, 0x296)--;
                if (DS_FIELD_R(u8, self, 0x295) >= func_02067b54(list)) {
                    DS_FIELD_W(u8, self, 0x295, func_02067b54(list) - 1);
                }
                if (DS_FIELD_R(u8, self, 0x296) >= func_02067b54(list)) {
                    DS_FIELD_W(u8, self, 0x296, func_02067b54(list) - 1);
                }
                func_020a6bb4(self, list, a_va, b_va, dir, DS_FIELD_R(u8, self, 0x295), DS_FIELD_R(u8, self, 0x296));
                t1.v = vec_mag(DS_PTR(Vec3, dir));
            } else {
                *out = 0;
                t1.v = step.v - t1.v;
                vec_sub(&d_end1, b, a);
                vec_set_len(&d_end1, t1);
                vec_sub(&e_end1, a, &d_end1);
                vec_set(DS_PTR(Vec3, pos), &e_end1);
                *moving = 0;
                return;
            }
        }
    } else {
        t3.v = -FX_ONE;
        t1.v = fx_mul_v(step.v, t3);
        t3.v = vec_dist(DS_PTR(Vec3, pos), b);
        while (t1.v > 0) {
            if (t3.v >= t1.v) {
                rem_b.v = t3.v - t1.v;
                vec_sub(&d_fwd2, DS_PTR(Vec3, pos), b);
                vec_set_len(&d_fwd2, rem_b);
                d_fwd2.x += b->x;
                d_fwd2.y += b->y;
                d_fwd2.z += b->z;
                vec_set(DS_PTR(Vec3, pos), &d_fwd2);
                break;
            }
            if (DS_FIELD_R(u8, self, 0x295) < (u32) (func_02067b54(list) - 1) || DS_FIELD_R(u8, self, 0x241) != 0) {
                t1.v -= t3.v;
                vec_set(DS_PTR(Vec3, pos), b);
                DS_FIELD_R(u8, self, 0x295)++;
                DS_FIELD_R(u8, self, 0x296)++;
                if (DS_FIELD_R(u8, self, 0x295) >= func_02067b54(list)) {
                    DS_FIELD_W(u8, self, 0x295, 0);
                }
                if (DS_FIELD_R(u8, self, 0x296) >= func_02067b54(list)) {
                    DS_FIELD_W(u8, self, 0x296, 0);
                }
                func_020a6bb4(self, list, a_va, b_va, dir, DS_FIELD_R(u8, self, 0x295), DS_FIELD_R(u8, self, 0x296));
                t3.v = vec_mag(DS_PTR(Vec3, dir));
            } else {
                *out   = 0;
                step.v = t1.v - t3.v;
                vec_sub(&d_end2, b, a);
                vec_set_len(&d_end2, step);
                vec_sub(&e_end2, b, &d_end2);
                vec_set(DS_PTR(Vec3, pos), &e_end2);
                *moving = 0;
                return;
            }
        }
    }
    {
        ds_ptr mark = ds_stack_mark();
        ds_ptr res_va = ds_stack_alloc(sizeof(s32));

        func_020a6a9c(res_va, self, a_va, pos, dir);
        *out = DS_FIELD_R(s32, res_va, 0);
        ds_stack_restore(mark);
    }
}
