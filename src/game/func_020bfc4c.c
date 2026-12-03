/* Converted from lsw2-cpp (func_020bfc4c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct {
    s32 x, y, z;} Vec3;

typedef struct {
    u16 v;} Ang;

typedef struct {
    s32 v;} Fx;

typedef struct {
    u16 a;
    u16 b;
    u16 c;
    u16 pad;
    s32 dist;
    s32 speed;} Orbit;

typedef struct {
    u8 pad0[0x24];
    Vec3 pos;
    u8 pad30[0x45 - 0x30];
    u8 dirty;
    u8 pad46[0x4c - 0x46];
    s32 idx;} Obj;

typedef struct {
    u8 pad0[0x24];
    u16 rate;} Ctl;

static inline s32 FX_MUL(s32 a, s32 b) {
    s64 t = 0x800; t += (s64) a * b; return (s32) (t >> 12);
}

static inline s16 SinIdx(int idx) {
    return DS_ADDR(data_020f88c4)[(idx >> 4) << 1];
}

static inline s16 CosIdx(int idx) {
    return DS_ADDR(data_020f88c4)[((idx >> 4) << 1) + 1];
}

static inline Ang ang_add(s32 a, Ang b) {
    Ang r;
    r.v = a + b.v;
    return r;
}

static inline s32 vec_differs(const Vec3 *a, const Vec3 *b) {
    if (a->x != b->x || a->y != b->y || a->z != b->z) {
        return 1;
    }
    return 0;
}

static inline void vec_set(Vec3 *d, const Vec3 *s) {
    if (d != s) {
        d->x = s->x;
        d->y = s->y;
        d->z = s->z;
    }
}

void func_020bfc4c(ds_ptr ctl_va, ds_ptr obj_va, s32 scale) {
    Ctl *ctl = (ctl_va != 0u) ? DS_PTR(Ctl, ctl_va) : NULL;
    Obj *obj = (obj_va != 0u) ? DS_PTR(Obj, obj_va) : NULL;
    Orbit *o = DS_ADDR(data_0210ecf4)[obj->idx];
    Vec3 v;
    Ang d;
    s32 x, y, z, t, s, c;
    s32 ang = o->a;
    s32 b = o->b;
    s32 g = o->c;

    x = 0;
    y = FX_MUL(o->dist, 0x1000);
    z = 0;
    s = SinIdx(ang);
    c = CosIdx(ang);
    t = FX_MUL(x, c) - FX_MUL(y, s);
    y = FX_MUL(y, c) + FX_MUL(x, s);
    x = t;
    s = SinIdx(b);
    c = CosIdx(b);
    t = FX_MUL(y, c) - FX_MUL(z, s);
    z = FX_MUL(z, c) + FX_MUL(y, s);
    y = t;
    s = SinIdx(g);
    c = CosIdx(g);
    t = FX_MUL(x, c) + FX_MUL(z, s);
    z = FX_MUL(z, c) - FX_MUL(x, s);
    x = t;

    d.v = FX_MUL(ctl->rate, scale.v);
    o->a = ang_add(ang, d).v;
    o->dist += FX_MUL(o->speed, scale.v);

    v.x = obj->pos.x + FX_MUL(x, scale.v);
    v.y = obj->pos.y + FX_MUL(y, scale.v);
    v.z = obj->pos.z + FX_MUL(z, scale.v);
    if (vec_differs(&obj->pos, &v)) {
        vec_set(&obj->pos, &v);
        obj->dirty = 1;
    }
}
