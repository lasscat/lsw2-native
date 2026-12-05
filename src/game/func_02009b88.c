/* Converted from lsw2-cpp (func_02009b88) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct {
    s32 x;
    s32 y;
    s32 z;
} Vec3;

typedef struct {
    s32 v;
} Scalar;

typedef struct {
    ds_ptr vptr;
    Vec3 pos;
    s32 f10;
    s32 a0;
    s32 a1;
    s32 a2;
    s32 sum;
    u8 f24[4];
    s32 half;
    s32 radius;
} Capsule;

typedef struct {
    ds_ptr vptr;
    Vec3 pos;
    s32 f10;
    s32 a0;
    s32 a1;
    s32 a2;
    s32 sum;
    u8 f24[4];
    s16 h0;
    s16 h1;
    s16 h2;
    s32 w;
} Sphere;

static inline void vec_set(Vec3 *d, const Vec3 *s) {
    if (d != s) {
        d->x = s->x;
        d->y = s->y;
        d->z = s->z;
    }
}

static inline void vec_set3(Vec3 *v, s32 x, s32 y, s32 z) {
    v->x = x;
    v->y = y;
    v->z = z;
}

static inline Vec3 *vec_make(Vec3 *v, s32 x, s32 y, s32 z) {
    v->x = x;
    v->y = y;
    v->z = z;
    return v;
}

enum {
    FX_ONE = 0x1000
};

static inline s32 fx_sq(s32 a) {
    return (s32) (((s64) a * a + 0x800) >> 12);
}

static inline int in_disc(Capsule *c, const Vec3 *v) {
    s32 r = fx_sq(c->radius);
    return fx_sq(v->x) + fx_sq(v->z) <= r;
}

static inline s32 cap_top(ds_ptr c_va, const Capsule *c) {
    ds_ptr t_va = ds_stack_alloc((u32) sizeof(Scalar));
    Scalar *t = DS_PTR(Scalar, t_va);
    DS_UNUSED(c);
    func_0204d2a4(t_va, c_va);
    return t->v;
}

static inline s32 cap_bottom(ds_ptr c_va, const Capsule *c) {
    ds_ptr t_va = ds_stack_alloc((u32) sizeof(Scalar));
    Scalar *t = DS_PTR(Scalar, t_va);
    DS_UNUSED(c);
    func_0204d2b8(t_va, c_va);
    return t->v;
}

static inline void ray_top(ds_ptr hit_va, ds_ptr c_va, ds_ptr pos_va,
                           const Capsule *c, const Vec3 *pos, const Vec3 *dir) {
    ds_ptr t_va = ds_stack_alloc((u32) sizeof(Scalar));
    Scalar *t = DS_PTR(Scalar, t_va);
    ds_vec3 dv;
    DS_UNUSED(c);
    DS_UNUSED(pos);
    func_0204d2a4(t_va, c_va);
    dv.x = dir->x;
    dv.y = dir->y;
    dv.z = dir->z;
    func_02008f50(hit_va, t->v, pos_va, dv);
}

static inline void ray_bottom(ds_ptr hit_va, ds_ptr c_va, ds_ptr pos_va,
                              const Capsule *c, const Vec3 *pos, const Vec3 *dir) {
    ds_ptr t_va = ds_stack_alloc((u32) sizeof(Scalar));
    Scalar *t = DS_PTR(Scalar, t_va);
    ds_vec3 dv;
    DS_UNUSED(c);
    DS_UNUSED(pos);
    func_0204d2b8(t_va, c_va);
    dv.x = dir->x;
    dv.y = dir->y;
    dv.z = dir->z;
    func_02008f50(hit_va, t->v, pos_va, dv);
}

static inline void sphere_radius(ds_ptr s_va, s32 r) {
    func_0204f760((s32) s_va, r);
}

/* Capsule end-cap test: if pos lies above the top (or below the bottom) of the
 * capsule, out = (0, +-1.0, 0) when pos, or the point where the ray from pos
 * along dir meets that end height, is inside the cap disc. Otherwise a sphere
 * at the capsule centre with the capsule radius is tested via func_0200913c
 * and its result copied to out.
 */
void func_02009b88(ds_ptr out_va, ds_ptr pos_va, ds_ptr dir_va, ds_ptr c_va) {
    Vec3 *out = DS_PTR(Vec3, out_va);
    Vec3 *pos = DS_PTR(Vec3, pos_va);
    Vec3 *dir = DS_PTR(Vec3, dir_va);
    Capsule *c = DS_PTR(Capsule, c_va);
    ds_ptr mark;
    ds_ptr hit_va, hit2_va, s_va, res_va;
    Vec3 *hit;
    Vec3 *hit2;
    Sphere *s;
    Vec3 *res;
    ds_vec3 dv;
    Vec3 d;
    Vec3 d2;
    Vec3 e;
    Vec3 e2;
    Vec3 up1;
    Vec3 up2;
    Vec3 dn1;
    Vec3 dn2;

    mark = ds_stack_mark();
    hit_va = ds_stack_alloc((u32) sizeof(Vec3));
    hit2_va = ds_stack_alloc((u32) sizeof(Vec3));
    s_va = ds_stack_alloc((u32) sizeof(Sphere));
    res_va = ds_stack_alloc((u32) sizeof(Vec3));
    hit = DS_PTR(Vec3, hit_va);
    hit2 = DS_PTR(Vec3, hit2_va);
    s = DS_PTR(Sphere, s_va);
    res = DS_PTR(Vec3, res_va);

    dv.x = dir->x;
    dv.y = dir->y;
    dv.z = dir->z;

    vec_set3(out, 0, 0, 0);
    if (pos->y >= cap_top(c_va, c)) {
        s32 x = c->pos.x;
        s32 y;
        s32 z = c->pos.z;

        y = cap_top(c_va, c);
        vec_set3(&d, x - pos->x, y - pos->y, z - pos->z);
        if (in_disc(c, &d)) {
            vec_set(out, vec_make(&up1, 0, FX_ONE, 0));
            ds_stack_restore(mark);
            return;
        }
        ray_top(hit_va, c_va, pos_va, c, pos, dir);
        vec_set3(&e, x - hit->x, y - hit->y, z - hit->z);
        vec_set(&d, &e);
        if (in_disc(c, &d)) {
            vec_set(out, vec_make(&up2, 0, FX_ONE, 0));
        }
        ds_stack_restore(mark);
        return;
    }
    if (pos->y <= cap_bottom(c_va, c)) {
        s32 x = c->pos.x;
        s32 y;
        s32 z = c->pos.z;

        y = cap_top(c_va, c);
        vec_set3(&d2, x - pos->x, y - pos->y, z - pos->z);
        if (in_disc(c, &d2)) {
            vec_set(out, vec_make(&dn1, 0, -FX_ONE, 0));
            ds_stack_restore(mark);
            return;
        }
        ray_bottom(hit2_va, c_va, pos_va, c, pos, dir);
        vec_set3(&e2, x - hit2->x, y - hit2->y, z - hit2->z);
        vec_set(&d2, &e2);
        if (in_disc(c, &d2)) {
            vec_set(out, vec_make(&dn2, 0, -FX_ONE, 0));
        }
        ds_stack_restore(mark);
        return;
    }
    s->vptr  = DS_ADDR(data_020fcd18);
    s->pos.x = 0;
    s->pos.y = 0;
    s->pos.z = 0;
    s->f10   = 0;
    s->a0    = 0;
    s->a1    = 0;
    s->a2    = 0;
    s->sum   = 0;
    func_0200af88(ds_host_to_va(&s->f24[0]), -1);
    s->f24[2] = 0;
    s->vptr   = DS_ADDR(data_020fe4a8);
    s->h0     = 0;
    s->h1     = 0;
    s->h2     = 0;
    s->w      = 0;
    s->f24[1] = 0;
    vec_set(&s->pos, &c->pos);
    sphere_radius(s_va, c->radius);
    func_0200913c(res_va, pos_va, dv, s_va);
    vec_set(out, res);
    ds_stack_restore(mark);
}
