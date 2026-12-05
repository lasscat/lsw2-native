/* Converted from lsw2-cpp (func_020bf9f0) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct {
    s32 x, y, z;} Vec3;

typedef struct {
    u16 v;} Ang;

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
    Ang rate;} Ctl;

static inline s32 FX_MUL(s32 a, s32 b) {
    return (s32) (((s64) a * b + 0x800LL) >> 12);
}

static inline s16 SinIdx(int idx) {
    return DS_FIELD_R(s16, DS_ADDR(data_020f88c4), (u32) (idx >> 4) * 4u);
}

static inline s16 CosIdx(int idx) {
    return DS_FIELD_R(s16, DS_ADDR(data_020f88c4), (u32) (idx >> 4) * 4u + 2u);
}

static inline Ang ang_add(u16 a, Ang b) {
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

void func_020bf9f0(ds_ptr ctl_va, ds_ptr obj_va) {
    Ctl *ctl = (ctl_va != 0u) ? DS_PTR(Ctl, ctl_va) : NULL;
    Obj *obj = (obj_va != 0u) ? DS_PTR(Obj, obj_va) : NULL;
    Orbit *o = DS_PTR(Orbit, DS_ADDR(data_0210ecf4) + (u32) obj->idx * 0x10u);
    Vec3 v;
    s32 x, y, z, t, s, c;
    u16 a = o->a;
    u16 b = o->b;
    u16 g = o->c;

    x = 0;
    y = FX_MUL(o->dist, 0x1000);
    z = 0;
    s = SinIdx(a);
    c = CosIdx(a);
    t = FX_MUL(x, c) - FX_MUL(y, s);
    y = FX_MUL(y, c) + FX_MUL(x, s);
    x = t;
    s = SinIdx(b);
    c = CosIdx(b);
    t = FX_MUL(y, c) - FX_MUL(z, s);
    z = FX_MUL(z, c) + FX_MUL(y, s);
    y = t;
    c = CosIdx(g);
    t = FX_MUL(x, c) + FX_MUL(z, SinIdx(g));
    z = FX_MUL(z, c) - FX_MUL(x, SinIdx(g));
    x = t;

    o->a = ang_add(o->a, ctl->rate).v;
    o->dist += o->speed;

    v.x = obj->pos.x + x;
    v.y = obj->pos.y + y;
    v.z = obj->pos.z + z;
    if (vec_differs(&obj->pos, &v)) {
        vec_set(&obj->pos, &v);
        obj->dirty = 1;
    }
}
