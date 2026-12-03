/* Converted from lsw2-cpp (func_020a6cac) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct {
    s16 x, y, z;} Pt16;

typedef struct {
    s32 x, y, z;} Vec3;

typedef struct {
    s32 v;} Fx;

static inline void vec_set(Vec3 *d, const Vec3 *s) {
    if (d != s) {
        d->x = s->x;
        d->y = s->y;
        d->z = s->z;
    }
}

void func_020a6cac(ds_ptr self_va, ds_ptr r1, s32 t, s32 a, s32 b, ds_ptr list) {
    u8 *self = (self_va != 0u) ? DS_PTR(u8, self_va) : NULL;
    u32 lo = self[0x295];
    u32 hi = self[0x296];
    u32 ia, ib;
    s32 x, y, z;
    Pt16 *p;
    Vec3 tmp;
    Vec3 pa;
    Vec3 pb;

    if (lo > hi) {
        u32 s = lo;
        lo    = hi;
        hi    = s;
        tmp.x = a.x;
        tmp.y = a.y;
        tmp.z = a.z;
        vec_set(&a, &b);
        vec_set(&b, &tmp);
        t.v = 0x1000 - t.v;
    }
    ia = func_020a6efc(self, lo, hi);
    ib = func_020a6f3c(self, lo, hi);
    if (ia >= func_02067b54(list)) {
        return;
    }
    p    = func_02067b48(list, ia);
    z    = p->z << 12;
    y    = p->y << 12;
    x    = p->x << 12;
    pa.x = x;
    pa.y = y;
    pa.z = z;
    if (func_020a6e98(self, lo, hi) != 0) {
        p    = func_02067b48(list, ib);
        z    = p->z << 12;
        y    = p->y << 12;
        x    = p->x << 12;
        pb.x = x;
        pb.y = y;
        pb.z = z;
        func_020a6f80(self, r1, t, &a, &b, &pa, &pb, lo, hi, ia, ib);
    } else {
        func_020a827c(self, r1, t, &a, &b, &pa, lo, hi, ia);
    }
}
