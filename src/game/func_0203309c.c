/* Converted from lsw2-cpp (func_0203309c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

enum {
    DIV_MODE_64_64 = 2,
    SQRT_MODE_64   = 1,
    MATH_BUSY      = 0x8000
};

enum {
    FX_SHIFT = 12,
    FX_HALF  = 0x800,
    FX_ONE   = 0x1000
};

typedef struct Fx {
    s32 v;
} Fx;

typedef struct {
    s32 x;
    s32 y;
    s32 z;
} Vec3;

typedef struct {
    s32 v;
} Dist;

typedef struct {
    u8 pad00[4];
    ds_ptr actor;
    u8 pad08[8];
    Vec3 pos;
    s32 radius;
    Vec3 dir;
    Fx speed;
    s32 f30;
    s32 f34;
    u16 f38;
    u16 id;
    u8 pad3c;
    u8 f3d;
} Mover;

static inline void vec_copy(Vec3 *d, const Vec3 *s) {
    if (d != s) {
        d->x = s->x;
        d->y = s->y;
        d->z = s->z;
    }
}

static inline void vec_sub(const Vec3 *a, const Vec3 *b, Vec3 *d) {
    s32 x, y, z;
    z    = a->z - b->z;
    y    = a->y - b->y;
    x    = a->x - b->x;
    d->x = x;
    d->y = y;
    d->z = z;
}

static inline s32 vec_mag(const Vec3 *v) {
    s64 t = (s64) v->x * v->x;
    u64 p;
    t += (s64) v->y * v->y;
    t += (s64) v->z * v->z;
    p = (u64) t << 2;
    DS_MMIO_W16(DS_REG_SQRTCNT, (u16)SQRT_MODE_64);
    DS_MMIO_W32(DS_REG_SQRT_PARAM, (u32)p);
    DS_MMIO_W32(DS_REG_SQRT_PARAM + 4u, (u32)(p >> 32));
    while ((DS_MMIO_R16(DS_REG_SQRTCNT) & MATH_BUSY) != 0u) {
    }
    return (s32)(DS_MMIO_R32(DS_REG_SQRT_RESULT) + 1u) >> 1;
}

static inline void vec_normalize(const Vec3 *s, Vec3 *d) {
    s64 t;
    s64 div;
    s32 sqrt_val;
    u64 p;

    t  = (s64) s->x * s->x;
    t += (s64) s->y * s->y;
    t += (s64) s->z * s->z;

    DS_MMIO_W16(DS_REG_DIVCNT, (u16)DIV_MODE_64_64);
    DS_MMIO_W32(DS_REG_DIV_NUMER, 0u);
    DS_MMIO_W32(DS_REG_DIV_NUMER + 4u, 0x01000000u);
    DS_MMIO_W32(DS_REG_DIV_DENOM, (u32)(u64)t);
    DS_MMIO_W32(DS_REG_DIV_DENOM + 4u, (u32)((u64)t >> 32));

    DS_MMIO_W16(DS_REG_SQRTCNT, (u16)SQRT_MODE_64);
    p = (u64)t << 2;
    DS_MMIO_W32(DS_REG_SQRT_PARAM, (u32)p);
    DS_MMIO_W32(DS_REG_SQRT_PARAM + 4u, (u32)(p >> 32));

    while ((DS_MMIO_R16(DS_REG_SQRTCNT) & MATH_BUSY) != 0u) {
    }
    sqrt_val = (s32) DS_MMIO_R32(DS_REG_SQRT_RESULT);

    while ((DS_MMIO_R16(DS_REG_DIVCNT) & MATH_BUSY) != 0u) {
    }
    div = (s64) (((u64) DS_MMIO_R32(DS_REG_DIV_RESULT + 4u) << 32) |
                 (u64) DS_MMIO_R32(DS_REG_DIV_RESULT));

    div *= (s64) sqrt_val;

    d->x = (s32) ((div * s->x + ((s64)1 << 44)) >> 45);
    d->y = (s32) ((div * s->y + ((s64)1 << 44)) >> 45);
    d->z = (s32) ((div * s->z + ((s64)1 << 44)) >> 45);
}

static inline s32 fx_mul(s32 a, Fx b) {
    return (s32) (((s64) a * b.v + FX_HALF) >> FX_SHIFT);
}

static inline void vec_scale_x(Vec3 *v, const Fx *s) {
    v->x = fx_mul(v->x, *s);
}

static inline void vec_scale_xy(Vec3 *v, const Fx *s) {
    vec_scale_x(v, s);
    v->y = fx_mul(v->y, *s);
}

static inline void vec_scale(Vec3 *v, const Fx *s) {
    vec_scale_xy(v, s);
    v->z = fx_mul(v->z, *s);
}

void func_0203309c(ds_ptr self_va) {
    Mover *self = DS_PTR(Mover, self_va);
    ds_ptr actor = self->actor;
    ds_ptr mark = ds_stack_mark();
    ds_ptr ret_va = ds_stack_alloc(sizeof(Dist));
    Vec3 *zero = DS_PTR(Vec3, DS_ADDR(data_020ff9b4));
    Vec3 d;
    s32 dist;
    s32 reset;

    DS_FIELD_W(u32, actor, 8u, DS_FIELD_R(u32, actor, 8u) & ~0x200u);
    func_0201812c(actor, (ds_ptr)((u32)self_va + 0x10u), 0);
    vec_sub(&self->pos, DS_PTR(Vec3, (u32)actor + 0xb0u), &d);
    if ((DS_FIELD_R(u32, actor, 8u) & 0x20u) == 0x20u) {
        d.y = 0;
    }
    dist = vec_mag(&d);
    if (dist > self->radius) {
        reset = 0;
        if (self->speed.v < 0) {
            DS_VCALL(actor, 0x3cu, void (*)(ds_ptr, ds_ptr, u16), ret_va, actor, self->id);
            self->speed.v = DS_FIELD_R(s32, ret_va, 0u);
        }
        if (self->speed.v == 0) {
            self->speed.v = FX_ONE;
            reset         = 1;
        }
        if (d.x == 0 && d.y == 0 && d.z == 0) {
            vec_copy(&d, zero);
        } else {
            vec_normalize(&d, &d);
        }
        vec_copy(&self->dir, &d);
        if (dist - self->radius < self->speed.v) {
            self->speed.v = dist - self->radius;
        }
        vec_scale(&self->dir, &self->speed);
        self->f38 = (u16)(FX_Div(dist - self->radius, self->speed.v) >> 12);
        DS_VCALL(actor, 0x24u, void (*)(ds_ptr, u16, s32, s32, s32), actor, self->id, 1, 1, 0);
        if (reset) {
            vec_copy(&self->dir, zero);
        }
    } else {
        self->f38 = 0;
    }
    if (self->f3d) {
        self->f30 = (s32)func_0202cb68((ds_ptr)((u32)actor + 0x5e0u));
        self->f34 = (s32)func_0202cb7c((ds_ptr)((u32)actor + 0x5e0u));
    }
    ds_stack_restore(mark);
}
