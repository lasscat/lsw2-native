/* Converted from lsw2-cpp (func_02035274) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct {
    s32 v;} Fx;

/* Binary angle (0x10000 = full turn), as in the TU neighbour func_020344f0.cpp. */
struct Angle {
    u16 v;
    Angle() {}
    Angle(u16 x) : v(x) {}
    void operator=(Angle o) { v = o.v; }
};

typedef struct {
    Fx x;
    Fx y;
    Fx z;} VecFx;

typedef struct {
    Angle a;
    u8 f2;
    u8 f3;
    u8 f4;
    u8 f5;} Key;

typedef struct {
    u8 w[2];} Weights;

typedef struct {
    u8 pad0[8];
    u32 flags;
    u16 fc;
    u8 pade[0xb0 - 0xe];
    VecFx pos;
    u8 padbc[0xca - 0xbc];
    Angle yaw;
    u8 padcc[0xd4 - 0xcc];
    u8 fd4;} Entity;

typedef struct {
    u8 pad0[4];
    ds_ptr f4;
    u8 pad8[0x1e - 0x8];
    u8 f1e;
    u8 pad1f[0x54 - 0x1f];
    ds_ptr f54;
    u8 f58;} Obj;

static inline s32 fx_mul(s32 a, s32 b) {
    return (s32) (((s64) a * b + 0x800) >> 12);

static inline s32 abs_s(s32 x) {
    return x < 0 ? -x : x;
}

static inline void vec_set(VecFx *v, s32 x, s32 y, s32 z) {
    v->x.v = x;
    v->y.v = y;
    v->z.v = z;
}

static inline u16 ang_val(Angle a) { return a.v; }

static inline u16 ang_diff(u16 a, Angle b) { return a - b.v; }
static inline u16 atan_q(const Fx *z, const Fx *x) { return func_020985d8(x->v, z->v); }
static inline u16 atan_fx(Fx z, Fx x) { return atan_q(&z, &x); }
static inline void step_dir(VecFx *p, u16 a) {
    s32 s = DS_ADDR(data_020f88c4)[(a >> 4) << 1];
    s32 c = DS_ADDR(data_020f88c4)[((a >> 4) << 1) + 1];
    s32 x, z;

    x = fx_mul(s, 0xa000);
    z = fx_mul(c, 0xa000);
    x += p->x.v;
    z += p->z.v;
    vec_set(p, x, p->y.v, z);
}
/* Offset p by 10.0 (fx32 0xa000) along the heading yaw + off / yaw - off. */
static inline void step_p(VecFx *p, u16 yaw, Angle off) { step_dir(p, yaw + off.v); }
static inline void step_m(VecFx *p, u16 yaw, Angle off) { step_dir(p, yaw - off.v); }

void func_02035274(ds_ptr self_va) {
    Obj *self = (self_va != 0u) ? DS_PTR(Obj, self_va) : NULL;
    Key keys[2];
    VecFx pos;
    VecFx d;
    Fx radius;
    Key k32, k2c, k26, k20;
    Weights w;
    Entity *e;
    u16 diff;

    func_02034978(self);
    func_020344f0(self, 0);
    if (self->f1e & 2) {
        func_02030038(self);
        return;
    }
    radius.v = 0x32000;
    w = *(const Weights *) DS_ADDR(data_020ed284);
    func_0202732c(&keys[0]);
    func_0202732c(&keys[1]);
    func_0202732c(&k32);
    e = self->f54;
    if (e->flags & 0x802) {
        func_02034bd0(self, 1);
        return;
    }
    pos.x = e->pos.x;
    pos.y = e->pos.y;
    pos.z = e->pos.z;
    switch (self->f58) {
    case 0:
        { Angle o(0x6000); step_p(&pos, self->f54->yaw.v, o); }
        break;
    case 1:
        { Angle o(0x6000); step_m(&pos, self->f54->yaw.v, o); }
        break;
    case 2:
        { Angle o(0x4000); step_p(&pos, self->f54->yaw.v, o); }
        break;
    case 3:
        { Angle o(0x4000); step_m(&pos, self->f54->yaw.v, o); }
        break;
    case 4:
        break;
    }
    if (self->f54->fc == 0x2000) {
        if (func_0200aef8(&pos, &self->f4->pos, radius) != 0) {
            self->f54->fd4 = 1;
        }
    }
    func_02027590(&k2c, self->f4, &pos);
    func_02027348(&keys[0], &k2c);
    func_020278ac(&k26, self->f4);
    func_02027348(&keys[1], &k26);
    func_02027388(&k20, &keys[0], &w, 2);
    func_02027348(&k32, &k20);
    {
        Angle v;
        v.v = self->f4->yaw.v + ang_val(k32.a);
        func_02030540(self, k32.f2, v);
    }
    {
        Entity *ent = self->f4;
        Entity *oth = self->f54;
        d.z.v = oth->pos.z.v - ent->pos.z.v;
        d.y.v = oth->pos.y.v - ent->pos.y.v;
        d.x.v = oth->pos.x.v - ent->pos.x.v;
        diff = ang_diff(atan_fx(d.z, d.x), ent->yaw);
    }
    if (k32.f3 != 0 || abs_s((s16) diff) > 0x6000) {
        func_0202ff38(self);
    }
}
}
