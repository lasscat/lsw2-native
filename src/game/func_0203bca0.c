/* Converted from lsw2-cpp (func_0203bca0) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* NDS hardware divider / square-root unit (ARM9 I/O registers). */
enum {
    REG_DIVCNT      = 0x04000280u,
    REG_DIV_NUMER   = 0x04000290u,
    REG_DIV_DENOM   = 0x04000298u,
    REG_DIV_RESULT  = 0x040002A0u,
    REG_SQRTCNT     = 0x040002B0u,
    REG_SQRT_RESULT = 0x040002B4u,
    REG_SQRT_PARAM  = 0x040002B8u
};

enum {
    DIV_MODE_64_64 = 2,
    SQRT_MODE_64   = 1,
    MATH_BUSY      = 0x8000
};

/* 20.12 fixed point. */
enum {
    FX_ONE = 0x1000,
    FX_TWO = 0x2000
};

typedef struct {
    s32 x, y, z;
} Vec3;

typedef struct {
    s32 v;
} Fx;

static inline void vec_subr(const Vec3 *a, const Vec3 *b, Vec3 *o) {
    s32 z = a->z - b->z;
    s32 y = a->y - b->y;
    s32 x = a->x - b->x;
    o->x = x;
    o->y = y;
    o->z = z;
}

static inline bool vec_is_zero(const Vec3 *v) {
    return (v->x == 0) && (v->y == 0) && (v->z == 0);
}

static inline void vec_set(Vec3 *d, const Vec3 *s) {
    if (d != s) {
        d->x = s->x;
        d->y = s->y;
        d->z = s->z;
    }
}

static inline s32 fx_mulw(s32 a, Fx b) {
    return (s32) (((s64) a * b.v + 0x800) >> 12);
}

static inline void vec_scale_x(Vec3 *v, const Fx *s) {
    v->x = fx_mulw(v->x, *s);
}

static inline void vec_scale_xy(Vec3 *v, const Fx *s) {
    vec_scale_x(v, s);
    v->y = fx_mulw(v->y, *s);
}

static inline void vec_scale(Vec3 *v, const Fx *s) {
    vec_scale_xy(v, s);
    v->z = fx_mulw(v->z, *s);
}

/* v = v / |v| using the hardware divider (2^56 / |v|^2) and square root. */
static inline void vec_normalize(Vec3 *v) {
    s64 t;
    s32 sq;
    u32 lo;
    s32 hi;

    t = (s64) v->x * v->x;
    t += (s64) v->y * v->y;
    t += (s64) v->z * v->z;
    DS_MMIO_W16(REG_DIVCNT, (u16) DIV_MODE_64_64);
    DS_MMIO_W32(REG_DIV_NUMER, 0u);
    DS_MMIO_W32(REG_DIV_NUMER + 4u, 0x01000000u);
    DS_MMIO_W32(REG_DIV_DENOM, (u32) (u64) t);
    DS_MMIO_W32(REG_DIV_DENOM + 4u, (u32) ((u64) t >> 32));
    DS_MMIO_W16(REG_SQRTCNT, (u16) SQRT_MODE_64);
    DS_MMIO_W32(REG_SQRT_PARAM, (u32) ((u64) t << 2));
    DS_MMIO_W32(REG_SQRT_PARAM + 4u, (u32) (((u64) t << 2) >> 32));
    while ((DS_MMIO_R16(REG_SQRTCNT) & MATH_BUSY) != 0u) {
    }
    sq = (s32) DS_MMIO_R32(REG_SQRT_RESULT);
    while ((DS_MMIO_R16(REG_DIVCNT) & MATH_BUSY) != 0u) {
    }
    lo = DS_MMIO_R32(REG_DIV_RESULT);
    hi = (s32) DS_MMIO_R32(REG_DIV_RESULT + 4u);
    t  = (s64) (((u64) (u32) hi << 32) | (u64) lo);
    t  = t * sq;
    v->x = (s32) ((t * v->x + ((s64) 1 << 44)) >> 45);
    v->y = (s32) ((t * v->y + ((s64) 1 << 44)) >> 45);
    v->z = (s32) ((t * v->z + ((s64) 1 << 44)) >> 45);
}

/* Clears obj flag 0x200; d = self->pos - obj->pos, dist = |d| (hardware sqrt).
 * dist > 2.0: scale = obj slot-0x3c sret result for anim (0 is replaced by FX_ONE
 * and dir is reset to data_020ff9b4 at the end); dir = normalize(d) (
 * data_020ff9b4 when d is zero) scaled by min(scale, dist - 2.0); timer =
 * integer part of (dist - 2.0) / scale; anim = 0x69; obj slot 0x24 virtual gets
 * (anim, 1, 1, 0). dist <= 2.0: timer = 0. */
void func_0203bca0(ds_ptr self) {
    Vec3 d;
    s32 dflt;
    s32 dist;
    ds_ptr obj;
    s64 t;

    obj = DS_FIELD_R(ds_ptr, self, 4);
    DS_FIELD_W(u32, obj, 8, DS_FIELD_R(u32, obj, 8) & ~0x200u);
    vec_subr(DS_FIELD_PTR(Vec3, self, 0x34), DS_FIELD_PTR(Vec3, obj, 0xb0), &d);
    t = (s64) d.x * d.x;
    t += (s64) d.y * d.y;
    t += (s64) d.z * d.z;
    DS_MMIO_W16(REG_SQRTCNT, (u16) SQRT_MODE_64);
    DS_MMIO_W32(REG_SQRT_PARAM, (u32) ((u64) t << 2));
    DS_MMIO_W32(REG_SQRT_PARAM + 4u, (u32) (((u64) t << 2) >> 32));
    while ((DS_MMIO_R16(REG_SQRTCNT) & MATH_BUSY) != 0u) {
    }
    dist = ((s32) DS_MMIO_R32(REG_SQRT_RESULT) + 1) >> 1;
    if (dist > FX_TWO) {
        Fx scale;
        ds_ptr mark = ds_stack_mark();
        ds_ptr out_va = ds_stack_alloc(4u);

        dflt = 0;
        DS_VCALL(obj, 0x3cu, void (*)(ds_ptr, ds_ptr, s32), out_va, obj,
                 DS_FIELD_R(s32, self, 0x4c));
        scale.v = DS_FIELD_R(s32, out_va, 0);
        ds_stack_restore(mark);
        if (scale.v == 0) {
            scale.v = FX_ONE;
            dflt = 1;
        }
        if (vec_is_zero(&d)) {
            vec_set(&d, DS_PTR(Vec3, DS_ADDR(data_020ff9b4)));
        } else {
            vec_normalize(&d);
        }
        vec_set(DS_FIELD_PTR(Vec3, self, 0x40), &d);
        if (dist - FX_TWO < scale.v) {
            scale.v = dist - FX_TWO;
        }
        vec_scale(DS_FIELD_PTR(Vec3, self, 0x40), &scale);
        DS_FIELD_W(s16, self, 0x32, (s16) (FX_Div(dist - FX_TWO, scale.v) >> 12));
        DS_FIELD_W(s32, self, 0x4c, 0x69);
        DS_VCALL(obj, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), obj,
                 DS_FIELD_R(s32, self, 0x4c), 1, 1, 0);
        if (dflt) {
            vec_set(DS_FIELD_PTR(Vec3, self, 0x40),
                    DS_PTR(Vec3, DS_ADDR(data_020ff9b4)));
        }
    } else {
        DS_FIELD_W(s16, self, 0x32, 0);
    }
}
