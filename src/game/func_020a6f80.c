/* Converted from lsw2-cpp (func_020a6f80) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

enum {
    DIV_MODE_64_64  = 2,
    SQRT_MODE_64    = 1,
    MATH_BUSY       = 0x8000,
    FX_SHIFT        = 12,
    FX_ONE          = 0x1000,
    FX_HALF         = 0x800,
    MIN_DIR_LEN_SQ  = 16
};

typedef struct {
    s32 x;
    s32 y;
    s32 z;
} Vec3;

typedef struct {
    s32 v;
} Fx;

typedef struct {
    u8 pad[0x2d8];
    s32 f2d8; /* 0x2d8: Q12 divisor of the segment length */
    s32 f2dc; /* 0x2dc: Q12 factor of the segment length */
} Spline;

static inline s32 fx_mul(s32 a, s32 b) {
    return (s32) (((s64) a * b + FX_HALF) >> FX_SHIFT);
}

static inline void vec_set(Vec3 *d, const Vec3 *s) {
    if (d != s) {
        d->x = s->x;
        d->y = s->y;
        d->z = s->z;
    }
}

static inline void vec_sub(const Vec3 *a, const Vec3 *b, Vec3 *d) {
    s32 z = a->z - b->z;
    s32 y = a->y - b->y;
    s32 x = a->x - b->x;
    d->x  = x;
    d->y  = y;
    d->z  = z;
}

static inline void vec_add(const Vec3 *a, const Vec3 *b, Vec3 *d) {
    s32 z = a->z;
    s32 y;
    s32 x;
    z += b->z;
    y = a->y;
    y += b->y;
    x = a->x;
    x += b->x;
    d->x = x;
    d->y = y;
    d->z = z;
}

static inline void vec_unit(Vec3 *v) {
    if (v->x == 0 && v->y == 0 && v->z == 0) {
        vec_set(v, DS_PTR(const Vec3, DS_ADDR(data_020ff9b4)));
    } else {
        s64 sq = (s64) v->y * v->y;
        u64 q;
        s32 sv;
        u32 wlo;
        u32 whi;
        s64 dv;

        sq += (s64) v->x * v->x;
        sq += (s64) v->z * v->z;
        q = (u64) sq << 2;

        DS_MMIO_W16(0x04000280u, DIV_MODE_64_64);
        DS_MMIO_W32(0x04000290u, 0u);
        DS_MMIO_W32(0x04000294u, 0x01000000u);
        DS_MMIO_W32(0x04000298u, (u32) (u64) sq);
        DS_MMIO_W32(0x0400029cu, (u32) ((u64) sq >> 32));
        DS_MMIO_W16(0x040002b0u, SQRT_MODE_64);
        DS_MMIO_W32(0x040002b8u, (u32) q);
        DS_MMIO_W32(0x040002bcu, (u32) (q >> 32));
        while (DS_MMIO_R16(0x040002b0u) & MATH_BUSY) {
        }
        sv = (s32) DS_MMIO_R32(0x040002b4u);
        while (DS_MMIO_R16(0x04000280u) & MATH_BUSY) {
        }
        wlo = DS_MMIO_R32(0x040002a0u);
        whi = DS_MMIO_R32(0x040002a4u);
        dv = (s64) ((u64) wlo | ((u64) whi << 32));
        dv *= (s64) sv;
        v->x = (s32) ((dv * (s64) v->x + ((s64) 1 << 44)) >> 45);
        v->y = (s32) ((dv * (s64) v->y + ((s64) 1 << 44)) >> 45);
        v->z = (s32) ((dv * (s64) v->z + ((s64) 1 << 44)) >> 45);
    }
}

static inline s32 vec_mag(const Vec3 *v) {
    s64 sq = (s64) v->y * v->y;
    u64 q;

    sq += (s64) v->x * v->x;
    sq += (s64) v->z * v->z;
    q = (u64) sq << 2;
    DS_MMIO_W16(0x040002b0u, SQRT_MODE_64);
    DS_MMIO_W32(0x040002b8u, (u32) q);
    DS_MMIO_W32(0x040002bcu, (u32) (q >> 32));
    while (DS_MMIO_R16(0x040002b0u) & MATH_BUSY) {
    }
    return (s32) ((DS_MMIO_R32(0x040002b4u) + 1u) >> 1);
}

/* rotate about Y by the angle whose { sin, cos } pair is sc */
static inline void vec_rot_y(Vec3 *v, const s16 *sc) {
    s32 s = sc[0];
    s32 c = sc[1];
    s32 x = v->x;
    s32 z = v->z;
    s32 t;
    s64 m;

    m    = z;
    m    = (m * s + FX_HALF) >> FX_SHIFT;
    t    = (s32) m;
    v->x = fx_mul(x, c);
    v->x += t;
    m    = x;
    m    = (m * s + FX_HALF) >> FX_SHIFT;
    v->z = fx_mul(z, c) - (s32) m;
}

static inline void vec_scale(Vec3 *v, const Fx *s) {
    Fx x;
    Fx y;
    Fx z;
    x    = *s;
    v->x = fx_mul(v->x, x.v);
    y    = *s;
    v->y = fx_mul(v->y, y.v);
    z    = *s;
    v->z = fx_mul(v->z, z.v);
}

/* value of r, 0 for a null r */
static inline s32 fx_val(const Fx *r) {
    const Fx *p = r;
    s32 v       = 0;

    if (p) {
        v = p->v;
    }
    return v;
}

/* one component of the cubic Bezier p3*t^3 + 3*p2*t^2*u + 3*p1*t*u^2 + p0*u^3, u = 1 - t */
static inline s32 bez(const s32 *p0, const s32 *p2, const s32 *p3, const s32 *p1, int u, int t) {
    s32 r;
    s64 v;
    s64 w = (s64) *p0 * u;
    w     = (w + FX_HALF) >> FX_SHIFT;
    v     = (s64) *p3 * t;
    v     = (v + FX_HALF) >> FX_SHIFT;
    r     = fx_mul(fx_mul((s32) v, t), t) + fx_mul(fx_mul(fx_mul(*p2 * 3, t), t), u);
    return (r + fx_mul(fx_mul(fx_mul(*p1 * 3, t), u), u)) + fx_mul(fx_mul((s32) w, u), u);
}

/*
 * Point at parameter t (Q12) on the curved path segment from a (t = 0) to b (t = 1).
 * pb is the path point next to a and pa the one next to b (func_020a6cac fetches them from the point list).
 */
void func_020a6f80(ds_ptr self_va, ds_ptr out_va, s32 t, ds_ptr a_va, ds_ptr b_va, ds_ptr pa, ds_ptr pb, s32 lo, s32 hi, s32 ia, s32 ib) {
    Spline *self = (self_va != 0u) ? DS_PTR(Spline, self_va) : NULL;
    Vec3 *out = (out_va != 0u) ? DS_PTR(Vec3, out_va) : NULL;
    Vec3 *a = (a_va != 0u) ? DS_PTR(Vec3, a_va) : NULL;
    Vec3 *b = (b_va != 0u) ? DS_PTR(Vec3, b_va) : NULL;
    Vec3 d1;
    Vec3 d2;
    Vec3 *tan1;
    Vec3 d3;
    Vec3 d4;
    Fx *r1;
    s32 len2;
    Vec3 *tan2;
    Fx s1;
    s32 u;
    s32 c1z;
    s32 c1y;
    s32 c1x;
    Fx *r2;
    s32 len1;
    Fx s2;
    Vec3 c2;
    ds_ptr mark;
    ds_ptr r1_va;
    ds_ptr tan1_va;
    ds_ptr r2_va;
    ds_ptr tan2_va;

    DS_UNUSED(lo);
    DS_UNUSED(hi);
    DS_UNUSED(ia);
    DS_UNUSED(ib);

    mark = ds_stack_mark();
    r1_va = ds_stack_alloc((u32) sizeof(Fx));
    r1 = DS_PTR(Fx, r1_va);
    tan1_va = ds_stack_alloc((u32) sizeof(Vec3));
    tan1 = DS_PTR(Vec3, tan1_va);
    r2_va = ds_stack_alloc((u32) sizeof(Fx));
    r2 = DS_PTR(Fx, r2_va);
    tan2_va = ds_stack_alloc((u32) sizeof(Vec3));
    tan2 = DS_PTR(Vec3, tan2_va);

    u = FX_ONE - t;

    /* tangent and control point at b: |b - a| (hardware square root) */
    vec_sub(b, a, &d1);
    vec_sub(b, DS_PTR(const Vec3, pa), &d2);
    len1 = vec_mag(&d1);

    vec_unit(&d1);
    vec_unit(&d2);

    vec_add(&d1, &d2, tan1);
    func_020111c4(r1_va, tan1_va);
    if (fx_val(r1) < MIN_DIR_LEN_SQ) {
        ds_stack_restore(mark);
        return;
    }
    if (func_020a8214((s32) self_va, a_va, b_va, pa)) {
        vec_rot_y(tan1, DS_PTR(const s16, DS_ADDR(data_020f98c4)));
    } else {
        vec_rot_y(tan1, DS_PTR(const s16, DS_ADDR(data_020fb8c4)));
    }

    vec_unit(tan1);
    len1 = FX_Div(len1, self->f2d8);
    s1.v = fx_mul(len1, self->f2dc);
    vec_scale(tan1, &s1);
    c1z = tan1->z + b->z;
    c1y = tan1->y + b->y;
    c1x = tan1->x + b->x;

    /* tangent and control point at a: |a - b| (hardware square root) */
    vec_sub(a, DS_PTR(const Vec3, pb), &d3);
    vec_sub(a, b, &d4);
    len2 = vec_mag(&d4);

    vec_unit(&d3);
    vec_unit(&d4);

    vec_add(&d3, &d4, tan2);
    func_020111c4(r2_va, tan2_va);
    if (fx_val(r2) < MIN_DIR_LEN_SQ) {
        ds_stack_restore(mark);
        return;
    }
    if (func_020a8214((s32) self_va, pb, a_va, b_va)) {
        vec_rot_y(tan2, DS_PTR(const s16, DS_ADDR(data_020fb8c4)));
    } else {
        vec_rot_y(tan2, DS_PTR(const s16, DS_ADDR(data_020f98c4)));
    }

    vec_unit(tan2);
    len2 = FX_Div(len2, self->f2d8);
    s2.v = fx_mul(len2, self->f2dc);
    vec_scale(tan2, &s2);
    vec_add(tan2, a, &c2);

    out->x = bez(&a->x, &c1x, &b->x, &c2.x, u, t);
    out->y = bez(&a->y, &c1y, &b->y, &c2.y, u, t);
    out->z = bez(&a->z, &c1z, &b->z, &c2.z, u, t);
    ds_stack_restore(mark);
}
