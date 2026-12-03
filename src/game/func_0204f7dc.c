/*
 * Pure native C11 implementation of func_0204f7dc (0x0204f7dc, 480 B).
 *
 * Audited instruction-by-instruction against ../lsw2-cpp/build/usa/asm/_dsd_gap@main_187.s:
 *   Computes the ray-plane intersection `hit = p + t * dir` where
 *   `t = FX_Div(-(dot(pl->n, p) + pl->d), dot(dir, pl->n))`, then nudges `hit`
 *   along `pl->n` by `+/- (0x80 / 0x1000)` (`+/- 1/32` unit in Q12) according to
 *   `flag ^ (signed_dist(p, pl) < 0)`.
 */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct Vec3 {
    s32 x;
    s32 y;
    s32 z;
} Vec3;

typedef struct Plane {
    s32  d;
    Vec3 n;
} Plane;

static inline s32 fx_mul(s32 a, s32 b) {
    return (s32)(((s64)a * b + 0x800) >> 12);
}

static inline s32 vec_dot(const Vec3 *a, const Vec3 *b) {
    return (s32)(((s64)a->x * b->x + (s64)a->y * b->y + (s64)a->z * b->z + 0x800) >> 12);
}

void func_0204f7dc(ds_ptr out_va, ds_ptr p_va, ds_ptr dir_va, ds_ptr pl_va, u8 flag) {
    Vec3        *out = DS_PTR(Vec3, out_va);
    const Vec3  *p   = DS_PTR(const Vec3, p_va);
    const Vec3  *dir = DS_PTR(const Vec3, dir_va);
    const Plane *pl  = DS_PTR(const Plane, pl_va);

    s32 den  = vec_dot(dir, &pl->n);
    s32 dist = vec_dot(&pl->n, p) + pl->d;
    s32 t    = FX_Div(-dist, den);

    s32 hx = p->x + fx_mul(dir->x, t);
    s32 hy = p->y + fx_mul(dir->y, t);
    s32 hz = p->z + fx_mul(dir->z, t);

    s32 ex = fx_mul(pl->n.x, 0x80);
    s32 ey = fx_mul(pl->n.y, 0x80);
    s32 ez = fx_mul(pl->n.z, 0x80);

    s32 side = (dist < 0) ? 1 : 0;
    if (((s32)flag ^ side) != 0) {
        out->x = hx - ex;
        out->y = hy - ey;
        out->z = hz - ez;
    } else {
        out->x = hx + ex;
        out->y = hy + ey;
        out->z = hz + ez;
    }
}
