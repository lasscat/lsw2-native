/* Converted from lsw2-cpp (func_02006b74) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* ARM literal pool: .L_304 -> 0x020ff9b4 (zero vector), .L_308 -> 0x04000280
 * (DIVCNT), .L_30c -> 0x040002b4 (SQRT_RESULT), .L_310 -> 0x040002a0 (DIV_RESULT).
 * Frozen MMIO sequence (13 ops, exact width/order):
 *   W16 280, W32 290, W32 294, W32 298, W32 29c, W16 2b0, W32 2b8, W32 2bc,
 *   R16 2b0, R32 2b4, R16 280, R32 2a0, R32 2a4. */
enum {
    REG_DIVCNT         = 0x04000280,
    REG_DIV_NUMER      = 0x04000290,
    REG_DIV_DENOM      = 0x04000298,
    REG_DIV_RESULT     = 0x040002a0,
    REG_DIV_RESULT_HI  = 0x040002a4,
    REG_SQRTCNT        = 0x040002b0,
    REG_SQRT_RESULT    = 0x040002b4,
    REG_SQRT_PARAM     = 0x040002b8
};

enum {
    DIV_MODE_64_64 = 2,
    SQRT_MODE_64   = 1,
    MATH_BUSY      = 0x8000
};

enum {
    FX_SHIFT = 12,
    FX_HALF  = 0x800
};

enum {
    NEAR_TARGET_DIST = 0x6000, /* 6.0 in fx32 */
    FLAG_NEAR_TARGET = 0x200
};

typedef struct {
    s32 x;
    s32 y;
    s32 z;
} Vec3;

typedef struct {
    s32 v;
} Fx;

static inline void vec_sub(Vec3 *d, const Vec3 *a, const Vec3 *b) {
    s32 z = a->z - b->z;
    s32 y = a->y - b->y;
    s32 x = a->x - b->x;
    d->x = x;
    d->y = y;
    d->z = z;
}

static inline void vec_set(Vec3 *d, const Vec3 *s) {
    if (d != s) {
        d->x = s->x;
        d->y = s->y;
        d->z = s->z;
    }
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

static inline void vec_set_xyz(Vec3 *d, s32 x, s32 y, s32 z) {
    d->x = x;
    d->y = y;
    d->z = z;
}

/* Steps the object at arg0 toward the fx32 position `pos` in the XZ plane.
 * Returns at once when pos equals the object's position (+0xb0). Otherwise
 * dir = pos - position with y zeroed, normalised (Vec3 at data_020ff9b4 when
 * zero), and step = dir * 2.0 (func_02007f24 converts the double to fx32).
 * func_02007eb4 gives the XZ distance to pos: below 6.0 the object's flag
 * 0x200 (+8) is set and +0x60 gets the full offset pos - position; otherwise
 * +0x60 gets step and the flag is cleared. */
void func_02006b74(ds_ptr arg0, ds_vec3 pos) {
    Vec3 *cur = DS_PTR(Vec3, (u32) (arg0 + 0xb0u));
    Vec3 dir;
    Vec3 step;
    Vec3 rest;
    u32 dist;
    Fx step_len;
    ds_ptr mark;
    ds_ptr step_len_va;
    ds_ptr pos_va;
    ds_ptr out_va;

    {
        int px = pos.x;
        int py = pos.y;
        int pz = pos.z;
        int cx = cur->x;
        int cy = cur->y;
        int cz = cur->z;

        if (px == cx && py == cy && pz == cz) {
            return;
        }
        vec_set_xyz(&dir, px - cx, py - cy, pz - cz);
        dir.y = 0;
    }

    if (dir.x == 0 && dir.y == 0 && dir.z == 0) {
        vec_set(&dir, DS_PTR(Vec3, DS_ADDR(data_020ff9b4)));
    } else {
        s64 t;
        s32 sqrt_v;
        s64 div;
        u32 div_lo;
        u32 div_hi;

        t = (s64) dir.x * dir.x;
        t += (s64) dir.y * dir.y;
        t += (s64) dir.z * dir.z;

        DS_MMIO_W16(REG_DIVCNT, DIV_MODE_64_64);
        DS_MMIO_W32(REG_DIV_NUMER, 0u);
        DS_MMIO_W32(REG_DIV_NUMER + 4u, 0x01000000u);
        DS_MMIO_W32(REG_DIV_DENOM, (u32) (u64) t);
        DS_MMIO_W32(REG_DIV_DENOM + 4u, (u32) ((u64) t >> 32));
        DS_MMIO_W16(REG_SQRTCNT, SQRT_MODE_64);
        DS_MMIO_W32(REG_SQRT_PARAM, (u32) ((u64) t << 2));
        DS_MMIO_W32(REG_SQRT_PARAM + 4u, (u32) (((u64) t << 2) >> 32));

        while (DS_MMIO_R16(REG_SQRTCNT) & MATH_BUSY) {
        }
        sqrt_v = (s32) DS_MMIO_R32(REG_SQRT_RESULT);
        while (DS_MMIO_R16(REG_DIVCNT) & MATH_BUSY) {
        }
        div_lo = DS_MMIO_R32(REG_DIV_RESULT);
        div_hi = DS_MMIO_R32(REG_DIV_RESULT_HI);
        div = (s64) (((u64) div_hi << 32) | div_lo);
        div *= sqrt_v;

        dir.x = (s32) ((div * dir.x + ((s64) 1 << 44)) >> 45);
        dir.y = (s32) ((div * dir.y + ((s64) 1 << 44)) >> 45);
        dir.z = (s32) ((div * dir.z + ((s64) 1 << 44)) >> 45);
    }

    step.x = dir.x;
    step.y = dir.y;
    step.z = dir.z;

    mark        = ds_stack_mark();
    step_len_va = ds_stack_alloc(4);
    pos_va      = ds_stack_alloc(12);
    out_va      = ds_stack_alloc(12);
    DS_FIELD_W(s32, pos_va, 0, pos.x);
    DS_FIELD_W(s32, pos_va, 4, pos.y);
    DS_FIELD_W(s32, pos_va, 8, pos.z);

    func_02007f24(step_len_va, 2.0);
    step_len.v = DS_FIELD_R(s32, step_len_va, 0);
    vec_scale(&step, &step_len);

    func_02007eb4(out_va, (u32) (arg0 + 0xb0u), pos_va);
    dist = (u32) DS_FIELD_R(s32, out_va, 0);

    if ((s32) dist < NEAR_TARGET_DIST) {
        Vec3 pv;
        pv.x = pos.x;
        pv.y = pos.y;
        pv.z = pos.z;
        DS_FIELD_R(u32, arg0, 8) |= FLAG_NEAR_TARGET;
        vec_sub(&rest, &pv, cur);
        vec_set(DS_PTR(Vec3, (u32) (arg0 + 0x60u)), &rest);
    } else {
        vec_set(DS_PTR(Vec3, (u32) (arg0 + 0x60u)), &step);
        DS_FIELD_R(u32, arg0, 8) &= ~FLAG_NEAR_TARGET;
    }
    ds_stack_restore(mark);
}
