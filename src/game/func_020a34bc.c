/* Converted from lsw2-cpp (func_020a34bc) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

enum {
    REG_DIVCNT      = 0x04000280,
    REG_DIV_NUMER   = 0x04000290,
    REG_DIV_DENOM   = 0x04000298,
    REG_DIV_RESULT  = 0x040002a0,
    REG_SQRTCNT     = 0x040002b0,
    REG_SQRT_RESULT = 0x040002b4,
    REG_SQRT_PARAM  = 0x040002b8,
    DIV_MODE_64_64  = 2,
    SQRT_MODE_64    = 1,
    MATH_BUSY       = 0x8000,
    FX_SHIFT        = 12,
    FX_HALF         = 0x800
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

static inline void vec_set(Vec3 *d, const Vec3 *s) {
    if (d != s) {
        d->x = s->x;
        d->y = s->y;
        d->z = s->z;
    }
}

/* d = s / |s| as a Q12 unit vector. Zero vector handled by the caller. */
static inline void vec_normalize(Vec3 *d, const Vec3 *s) {
    s64 t;
    s32 sqrt;
    s64 div;
    u32 div_lo;
    u32 div_hi;
    u64 q;
    u32 busy;

    t = (s64) s->x * s->x;
    t += (s64) s->y * s->y;
    t += (s64) s->z * s->z;

    DS_MMIO_W16(REG_DIVCNT, DIV_MODE_64_64);
    DS_MMIO_W32(REG_DIV_NUMER, 0u);
    DS_MMIO_W32(REG_DIV_NUMER + 4u, 0x1000000u);
    DS_MMIO_W32(REG_DIV_DENOM, (u32) (u64) t);
    DS_MMIO_W32(REG_DIV_DENOM + 4u, (u32) ((u64) t >> 32));

    q = (u64) t << 2;
    DS_MMIO_W16(REG_SQRTCNT, SQRT_MODE_64);
    DS_MMIO_W32(REG_SQRT_PARAM, (u32) q);
    DS_MMIO_W32(REG_SQRT_PARAM + 4u, (u32) (q >> 32));

    do {
        busy = DS_MMIO_R16(REG_SQRTCNT);
    } while (busy & MATH_BUSY);
    sqrt = (s32) DS_MMIO_R32(REG_SQRT_RESULT);

    do {
        busy = DS_MMIO_R16(REG_DIVCNT);
    } while (busy & MATH_BUSY);
    div_lo = DS_MMIO_R32(REG_DIV_RESULT);
    div_hi = DS_MMIO_R32(0x040002A4u);
    div = (s64) (((u64) div_hi << 32) | (u64) div_lo);

    div *= sqrt;

    d->x = (s32) ((div * s->x + ((s64) 1 << 44)) >> 45);
    d->y = (s32) ((div * s->y + ((s64) 1 << 44)) >> 45);
    d->z = (s32) ((div * s->z + ((s64) 1 << 44)) >> 45);
}

static inline s32 fx_mul_p(s32 a, const Fx *b) {
    return (s32) (((s64) a * (s64) b->v + (s64) FX_HALF) >> FX_SHIFT);
}

typedef struct {
    u8 pad00[0x28];
    Vec3 pos;
    u8 pad34[0x15];
    u8 f49;
    u8 pad4a[0x1f5];
    u8 f23f;
    u8 f240;
    u8 pad241[0x10b];
    Vec3 target;
    u8 pad358[0x8];
    u8 f360;
    u8 pad361[3];
    Fx limit;
} Self;

static inline u32 vec_ne_u(const Vec3 *a, const Vec3 *b) {
    u32 ne = 0;

    if (a->x != b->x || a->y != b->y || a->z != b->z) {
        ne = 1;
    }
    return ne;
}

static inline void vec_sub(Vec3 *d, const Vec3 *a, const Vec3 *b) {
    s32 z = a->z - b->z;
    s32 y = a->y - b->y;
    s32 x = a->x - b->x;
    d->x  = x;
    d->y  = y;
    d->z  = z;
}

/* When f360 is set and neither f23f nor f240 is, and pos (0x28) lies farther than limit (0x364,
 * Q12) from target (0x34c), move pos onto the sphere of radius limit around target along the
 * target-to-pos line (pos = target - unit(target - pos) * limit), set f49 if pos changed, then pass
 * func_020a389c the ratio |scaled dir| / old distance (Q12 FX_Div). */
void func_020a34bc(ds_ptr self_va) {
    Self *self = (self_va != 0u) ? DS_PTR(Self, self_va) : NULL;
    s32 dz, dy, dx;
    Vec3 dir;
    Vec3 pos;
    Fx ratio;
    Fx len;
    Fx *len_p;
    Fx lim_z, lim_y, lim_x;
    s64 t;
    u64 q;
    u32 busy;
    s32 mag;

    if (!self->f360) {
        return;
    }
    if (self->f23f != 0 || self->f240 != 0) {
        return;
    }
    dy = self->target.y - self->pos.y;
    dx = self->target.x - self->pos.x;
    dz = self->target.z - self->pos.z;

    /* SQRT block 1: magnitude of the original target-to-pos vector. */
    t = (s64) dx * dx;
    t += (s64) dy * dy;
    t += (s64) dz * dz;
    q = (u64) t << 2;
    DS_MMIO_W16(REG_SQRTCNT, SQRT_MODE_64);
    DS_MMIO_W32(REG_SQRT_PARAM, (u32) q);
    DS_MMIO_W32(0x040002BCu, (u32) (q >> 32));
    do {
        busy = DS_MMIO_R16(REG_SQRTCNT);
    } while (busy & MATH_BUSY);
    mag = (s32) (DS_MMIO_R32(REG_SQRT_RESULT) + 1u) >> 1;
    if (mag <= self->limit.v) {
        return;
    }

    dir.x = dx;
    dir.y = dy;
    dir.z = dz;
    if (dx == 0 && dy == 0 && dz == 0) {
        vec_set(&dir, DS_PTR(const Vec3, DS_ADDR(data_020ff9b4)));
    } else {
        vec_normalize(&dir, &dir);
    }
    lim_x = self->limit;
    dir.x = fx_mul_p(dir.x, &lim_x);
    lim_y = self->limit;
    dir.y = fx_mul_p(dir.y, &lim_y);
    lim_z = self->limit;
    dir.z = fx_mul_p(dir.z, &lim_z);
    vec_sub(&pos, &self->target, &dir);
    if (vec_ne_u(&self->pos, &pos)) {
        vec_set(&self->pos, &pos);
        self->f49 = 1;
    }

    /* SQRT block 3: magnitude of the scaled direction vector. */
    t = (s64) dir.x * dir.x;
    t += (s64) dir.y * dir.y;
    t += (s64) dir.z * dir.z;
    q = (u64) t << 2;
    DS_MMIO_W16(REG_SQRTCNT, SQRT_MODE_64);
    DS_MMIO_W32(REG_SQRT_PARAM, (u32) q);
    DS_MMIO_W32(REG_SQRT_PARAM + 4u, (u32) (q >> 32));
    do {
        busy = DS_MMIO_R16(REG_SQRTCNT);
    } while (busy & MATH_BUSY);
    len.v = (s32) (DS_MMIO_R32(REG_SQRT_RESULT) + 1u) >> 1;

    /* SQRT block 4: magnitude of the original vector again, for the ratio. */
    t = (s64) dx * dx;
    t += (s64) dy * dy;
    t += (s64) dz * dz;
    q = (u64) t << 2;
    DS_MMIO_W16(REG_SQRTCNT, SQRT_MODE_64);
    DS_MMIO_W32(REG_SQRT_PARAM, (u32) q);
    DS_MMIO_W32(REG_SQRT_PARAM + 4u, (u32) (q >> 32));
    do {
        busy = DS_MMIO_R16(REG_SQRTCNT);
    } while (busy & MATH_BUSY);
    mag = (s32) (DS_MMIO_R32(REG_SQRT_RESULT) + 1u) >> 1;

    len_p   = &len;
    ratio.v = FX_Div(len_p->v, mag);
    func_020a389c(self_va, ratio.v);
}
