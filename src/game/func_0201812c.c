/* Converted from lsw2-cpp (func_0201812c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct {
    s32 v;} Fx;

typedef struct {
    u16 v;} Angle;

typedef struct {
    Fx x;
    Fx y;
    Fx z;} V3;

static inline void vec_copy(V3 *d, const V3 *s) {
    if (d != s) {
        d->x.v = s->x.v;
        d->y.v = s->y.v;
        d->z.v = s->z.v;
    }
}

static inline Angle fx_atan2(Fx x, Fx z) {
    Angle r;
    r.v = func_020985d8(x.v, z.v);
    return r;
}

static inline void set_yaw(ds_ptr a, Angle yaw) {
    if (DS_FIELD_R(u16, a, 0xca) != yaw.v) {
        DS_FIELD_W(u16, a, 0xca, yaw.v);
        DS_FIELD_W(u8, a, 0xd0, 1);
    }
}

void func_0201812c(ds_ptr a, ds_ptr b, s32 flag) {
    V3 d;
    V3 t;
    Fx qz;
    Fx qx;
    s32 v0;
    s32 v1;
    s32 v2;

    v2    = DS_FIELD_R(Fx, b, 0x8).v - DS_FIELD_R(s32, a, 0xb8);
    v1    = DS_FIELD_R(Fx, b, 0x4).v - DS_FIELD_R(s32, a, 0xb4);
    v0    = DS_FIELD_R(Fx, b, 0x0).v - DS_FIELD_R(s32, a, 0xb0);
    d.x.v = v0;
    d.y.v = v1;
    d.z.v = v2;
    if (flag) {
        v2    = DS_FIELD_R(s32, a, 0xb8) - DS_FIELD_R(Fx, b, 0x8).v;
        v1    = DS_FIELD_R(s32, a, 0xb4) - DS_FIELD_R(Fx, b, 0x4).v;
        v0    = DS_FIELD_R(s32, a, 0xb0) - DS_FIELD_R(Fx, b, 0x0).v;
        t.x.v = v0;
        t.y.v = v1;
        t.z.v = v2;
        vec_copy(&d, &t);
    }
    if (d.x.v == 0 && d.z.v == 0) {
        return;
    }
    qz = d.z;
    qx = d.x;
    set_yaw(a, fx_atan2(qx, qz));
}
