/* Converted from lsw2-cpp (func_02023374) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct {
    s32 x;
    s32 y;
    s32 z;} Vec3;

typedef struct {
    s32 v;} Fx;

/* Lowered decl-only C++ vtable classes: fields are accessed by ARM byte offset
   with DS_FIELD_R/W, and virtual slots are reached with DS_VCALL. */

static inline void vec_set(Vec3 *d, const Vec3 *s) {
    if (d != s) {
        d->x = s->x;
        d->y = s->y;
        d->z = s->z;
    }
}

static inline void vec_copy(Vec3 *d, const Vec3 *s) {
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
}

static inline s64 vec_sq(const Vec3 *v) {
    s32 x = v->x;
    s32 y = v->y;
    s32 z = v->z;
    s64 r = (s64) x * x;
    r += (s64) y * y;
    r += (s64) z * z;
    return r;
}

static inline int vec_ne(const Vec3 *a, const Vec3 *b) {
    if (a->x != b->x || a->y != b->y || a->z != b->z) {
        return 1;
    }
    return 0;
}

static inline void vec_sub(Vec3 *d, const Vec3 *a, const Vec3 *b) {
    d->x = a->x - b->x;
    d->y = a->y - b->y;
    d->z = a->z - b->z;
}

// DS hardware divider / square-root unit.
enum {
    REG_DIVCNT      = 0x04000280,
    REG_DIV_NUMER   = 0x04000290,
    REG_DIV_DENOM   = 0x04000298,
    REG_DIV_RESULT  = 0x040002A0,
    REG_SQRTCNT     = 0x040002B0,
    REG_SQRT_RESULT = 0x040002B4,
    REG_SQRT_PARAM  = 0x040002B8
};

enum {
    DIV_MODE_64_64 = 2,
    SQRT_MODE_64   = 1,
    MATH_BUSY      = 0x8000
};

// 20.12 fixed point.
enum {
    FX_SHIFT = 12,
    FX_HALF  = 0x800
};

// func_02007eb4 results below this (5.0 in 20.12) snap the object onto the target.
enum {
    SNAP_LIMIT = 0x5000
};

/* Object vtable slots (byte offsets): slot 0x24 = f24, child slot 0x50 = f50.
   ARM loads each vtable from [object, #0]. */
typedef void (*Fn24)(ds_ptr, s32, s32, s32, s32);
typedef void (*Fn50)(ds_ptr);

static inline s32 fx_mul(s32 a, Fx b) {
    return (s32) (((s64) a * b.v + FX_HALF) >> FX_SHIFT);
}

// v *= s, one component per helper level (x, then y, then z); each fx_mul
// takes its own by-value copy of *s.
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

// Moves obj (current position at +0xb0) toward target.
// target == current: set flag 0x200, store target, set f217 and notify the child (state 0xa9: obj slot 0x24
// with 0x56, f214 = 0xe, child slot 0x50; else child slot 0x24 with 0x78 and func_02016664).
// Otherwise dir = target - current with y = 0, normalised to a 20.12 unit vector (DS_GLOBAL(Vec3, data_020ff9b4) when zero),
// step = dir scaled by the value func_02007f24 writes; if func_02007eb4(current, target) < SNAP_LIMIT the
// object snaps as above (also clearing flag 0x20), else step is stored at +0x60 and flag 0x200 is cleared.
void func_02023374(ds_ptr obj_va, ds_vec3 target) {
    Vec3 dir;
    Vec3 step;
    s64 sq;
    s64 q;
    Vec3 t;
    Vec3 c;
    ds_ptr mark;
    ds_ptr target_va;
    ds_ptr scale_va;
    ds_ptr dist_va;
    Vec3 *tgt;
    Fx *scp;
    u32 *distp;
    ds_ptr child_va;

    mark = ds_stack_mark();
    target_va = ds_stack_alloc((u32) sizeof(Vec3));
    scale_va = ds_stack_alloc((u32) sizeof(Fx));
    dist_va = ds_stack_alloc((u32) sizeof(u32));
    tgt = DS_PTR(Vec3, target_va);
    scp = DS_PTR(Fx, scale_va);
    distp = DS_PTR(u32, dist_va);
    tgt->x = target.x;
    tgt->y = target.y;
    tgt->z = target.z;

    vec_copy(&t, tgt);
    vec_copy(&c, DS_PTR(const Vec3, obj_va + 0xb0u));

    if (t.x == c.x && t.y == c.y && t.z == c.z) {
        DS_FIELD_W(u32, obj_va, 8, DS_FIELD_R(u32, obj_va, 8) | 0x200u);
        if (vec_ne(DS_PTR(const Vec3, obj_va + 0xb0u), tgt)) {
            vec_set(DS_PTR(Vec3, obj_va + 0xb0u), tgt);
            DS_FIELD_W(u8, obj_va, 0xd1, 1);
        }
        DS_FIELD_W(u8, obj_va, 0x217, 1);
        child_va = DS_FIELD_R(ds_ptr, obj_va, 0x224);
        if (child_va == 0u) {
            ds_stack_restore(mark);
            return;
        }
        if (DS_FIELD_R(u16, child_va, 0x212) == 0xa9) {
            DS_VCALL(obj_va, 0x24, Fn24, obj_va, 0x56, 0, 1, 0);
            DS_FIELD_W(u8, obj_va, 0x214, 0xe);
            DS_VCALL(child_va, 0x50, Fn50, child_va);
        } else {
            DS_VCALL(child_va, 0x24, Fn24, child_va, 0x78, 0, 1, 0);
            func_02016664(child_va);
        }
        ds_stack_restore(mark);
        return;
    }
    vec_sub(&dir, &t, &c);
    dir.y = 0;
    if (dir.x == 0 && dir.y == 0 && dir.z == 0) {
        vec_set(&dir, DS_PTR(const Vec3, DS_ADDR(data_020ff9b4)));
    } else {
        s32 sqrt_v;
        s64 div;
        u32 div_lo;
        u32 div_hi;

        sq = vec_sq(&dir);
        /* q = (2^56 / sq) * ds_sqrt(4 * sq) = 2^57 / |dir|, so dir * q >> 45 is dir / |dir| in 20.12. */
        DS_MMIO_W16(0x04000280u, DIV_MODE_64_64);
        DS_MMIO_W32(0x04000290u, 0u);
        DS_MMIO_W32(0x04000294u, 0x01000000u);
        DS_MMIO_W32(0x04000298u, (u32) (u64) sq);
        DS_MMIO_W32(0x0400029Cu, (u32) ((u64) sq >> 32));
        DS_MMIO_W16(0x040002B0u, SQRT_MODE_64);
        DS_MMIO_W32(0x040002B8u, (u32) ((u64) sq << 2));
        DS_MMIO_W32(0x040002BCu, (u32) (((u64) sq << 2) >> 32));
        while (DS_MMIO_R16(0x040002B0u) & MATH_BUSY) {
        }
        sqrt_v = (s32) DS_MMIO_R32(0x040002B4u);
        while (DS_MMIO_R16(0x04000280u) & MATH_BUSY) {
        }
        div_lo = DS_MMIO_R32(0x040002A0u);
        div_hi = DS_MMIO_R32(0x040002A4u);
        div = (s64) (((u64) div_hi << 32) | div_lo);
        q = div * sqrt_v;
        dir.x = (s32) ((q * dir.x + ((s64) 1 << 44)) >> 45);
        dir.y = (s32) ((q * dir.y + ((s64) 1 << 44)) >> 45);
        dir.z = (s32) ((q * dir.z + ((s64) 1 << 44)) >> 45);
    }
    vec_copy(&step, &dir);
    func_02007f24(scale_va, 1.0);
    vec_scale(&step, scp);
    func_02007eb4(dist_va, obj_va + 0xb0u, target_va);
    if ((s32) *distp < SNAP_LIMIT) {
        DS_FIELD_W(u32, obj_va, 8, DS_FIELD_R(u32, obj_va, 8) | 0x200u);
        if (vec_ne(DS_PTR(const Vec3, obj_va + 0xb0u), tgt)) {
            vec_set(DS_PTR(Vec3, obj_va + 0xb0u), tgt);
            DS_FIELD_W(u8, obj_va, 0xd1, 1);
        }
        DS_FIELD_W(u8, obj_va, 0x217, 1);
        DS_FIELD_W(u32, obj_va, 8, DS_FIELD_R(u32, obj_va, 8) & ~0x20u);
        child_va = DS_FIELD_R(ds_ptr, obj_va, 0x224);
        if (child_va == 0u) {
            ds_stack_restore(mark);
            return;
        }
        if (DS_FIELD_R(u16, child_va, 0x212) == 0xa9) {
            DS_VCALL(obj_va, 0x24, Fn24, obj_va, 0x56, 0, 1, 0);
            DS_FIELD_W(u8, obj_va, 0x214, 0xe);
            DS_VCALL(child_va, 0x50, Fn50, child_va);
        } else {
            DS_VCALL(child_va, 0x24, Fn24, child_va, 0x78, 0, 1, 0);
            func_02016664(child_va);
        }
    } else {
        vec_set(DS_PTR(Vec3, obj_va + 0x60u), &step);
        DS_FIELD_W(u32, obj_va, 8, DS_FIELD_R(u32, obj_va, 8) & ~0x200u);
    }
    ds_stack_restore(mark);
}
