/* Converted from lsw2-cpp (func_0204cf4c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct {
    s32 x;
    s32 y;
    s32 z;} Vec;

enum {
    REG_DIVCNT      = 0x04000280,
    REG_DIV_NUMER   = 0x04000290,
    REG_DIV_DENOM   = 0x04000298,
    REG_DIV_RESULT  = 0x040002A0,
    REG_SQRTCNT     = 0x040002B0,
    REG_SQRT_RESULT = 0x040002B4,
    REG_SQRT_PARAM  = 0x040002B8
};

typedef struct {
    u32 x;
    u32 y;
    u32 z;} PVec;

typedef struct {
    u8 pad0[4];
    PVec pos;
    u8 pad10[0x18];
    s32 radius;} Shape;

static inline void vec_scale(Vec *d, const Vec *a, s32 s) {
    s32 z = (s32) (((s64) a->z * s + 0x800) >> 12);
    s32 y = (s32) (((s64) a->y * s + 0x800) >> 12);
    s32 x = (s32) (((s64) a->x * s + 0x800) >> 12);
    d->x  = x;
    d->y  = y;
    d->z  = z;
}

static inline void vec_add(Vec *d, const Vec *a, const PVec *b) {
    s32 x, y, z;

    z    = a->z;
    z    = b->z + z;
    y    = a->y;
    y    = b->y + y;
    x    = a->x;
    x    = b->x + x;
    d->x = x;
    d->y = y;
    d->z = z;
}

/* Flattens dir onto the XZ plane, normalizes it (falls back to DS_GLOBAL(Vec, data_020ff9b4)
   when zero), scales it by the fixed-point value at +0x28 and adds the
   vector at +4: out = pos + normalize(dir.x, 0, dir.z) * radius. */
void func_0204cf4c(ds_ptr out, ds_ptr base_va, ds_ptr dir_va) {
    Shape *base = (base_va != 0u) ? DS_PTR(Shape, base_va) : NULL;
    Vec *dir = (dir_va != 0u) ? DS_PTR(Vec, dir_va) : NULL;
    s32 horiz;
    Vec v;
    Vec r;
    s64 t;
    s32 sqrt;
    s64 div;
    s32 scale;

    v.x   = dir->x;
    v.y   = dir->y;
    v.z   = dir->z;
    v.y   = 0;
    horiz = 1;
    if (v.x == 0 && v.z == 0) {
        horiz = 0;
    }

    if (horiz) {
        if ((v.x == 0) && (v.y == 0) && (v.z == 0)) {
            if (&v != DS_PTR(Vec, DS_ADDR(data_020ff9b4))) {
                v.x = DS_GLOBAL(Vec, data_020ff9b4).x;
                v.y = DS_GLOBAL(Vec, data_020ff9b4).y;
                v.z = DS_GLOBAL(Vec, data_020ff9b4).z;
            }
        } else {
            t = (s64) v.x * v.x;
            t += (s64) v.y * v.y;
            t += (s64) v.z * v.z;

            DS_MMIO_W16(REG_DIVCNT, 2u);
            DS_MMIO_W32(REG_DIV_NUMER, 0u);
            DS_MMIO_W32(REG_DIV_NUMER + 4u, 0x01000000u);
            DS_MMIO_W32(REG_DIV_DENOM, (u32) t);
            DS_MMIO_W32(REG_DIV_DENOM + 4u, (u32) ((u64) t >> 32));

            DS_MMIO_W16(REG_SQRTCNT, 1u);
            DS_MMIO_W32(REG_SQRT_PARAM, (u32) ((u64) t << 2));
            DS_MMIO_W32(REG_SQRT_PARAM + 4u, (u32) (((u64) t << 2) >> 32));

            while (DS_MMIO_R16(REG_SQRTCNT) & 0x8000) {
            }
            sqrt = (s32) DS_MMIO_R32(REG_SQRT_RESULT);

            while (DS_MMIO_R16(REG_DIVCNT) & 0x8000) {
            }
            {
                u32 lo = DS_MMIO_R32(REG_DIV_RESULT);
                u32 hi = DS_MMIO_R32(REG_DIV_RESULT + 4u);
                div    = (s64) ((u64) lo | ((u64) hi << 32));
            }

            div *= sqrt;

            v.x = (s32) ((div * v.x + (1LL << 44)) >> 45);
            v.y = (s32) ((div * v.y + (1LL << 44)) >> 45);
            v.z = (s32) ((div * v.z + (1LL << 44)) >> 45);
        }
    }

    scale = base->radius;
    vec_scale(&r, &v, scale);
    vec_add(DS_PTR(Vec, out), &r, &base->pos);
}
