/* Converted from lsw2-cpp (func_020a16ac) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct {
    s32 v;} Fx;

typedef struct {
    u16 v;} Half;

typedef struct {
    s32 x;
    s32 y;
    s32 z;} Vec3;

typedef struct {
    Fx x;
    Fx y;
    Fx z;} FVec;

typedef struct {
    u8 pad0[0xb0];
    Vec3 pos;} Target;

typedef struct {
    u8 pad0[0x28];
    Vec3 pos;
    u8 pad1[0x42 - 0x34];
    Half rot_y;
    u8 pad2[0x48 - 0x44];
    u8 f48;
    u8 f49;
    u8 pad3[0x1d0 - 0x4a];
    ds_ptr tgt;
    u8 pad4[0x36c - 0x1d4];
    s8 mode;
    u8 pad5;
    Half cur;
    Half prev;
    Half step;} Obj;

static inline void vec_set(Vec3 *d, const Vec3 *s) {
    if (d != s) {
        d->x = s->x;
        d->y = s->y;
        d->z = s->z;
    }
}

static inline int vec_ne(const Vec3 *a, const Vec3 *b) {
    if (a->x != b->x || a->y != b->y || a->z != b->z) {
        return 1;
    }
    return 0;
}

static inline s32 fxmul(s32 a, s32 b) {
    return (s32) (((s64) a * b + 0x800) >> 12);
}

static inline int h_le(const Half *a, u16 b) {
    return a->v <= b;
}

static inline int h_ge(const Half *a, u16 b) {
    return a->v >= b;
}

static inline void h_add(Half *d, u16 a, Half b) {
    d->v = a + b.v;
}

static inline void h_sub(Half *d, u16 a, Half b) {
    d->v = a - b.v;
}

static inline void h_set(Half *d, Half s) {
    d->v = s.v;
}

static inline Half h_add_imm(const Half *a, u16 v, Half *k, Half *r) {
    Half b;
    *(u16 *) k = v;
    *(u16 *) &b = v;
    r->v = a->v + v;
    return *r;
}

static inline void set_rot_yo(Obj *obj, u16 old, Half a) {
    u16 v = *(volatile u16 *) &a.v; // FAKE: param copy is re-read from its stack slot
    if (old != v) {
        obj->rot_y.v = v;
        obj->f48 = 1;
    }
}

void func_020a16ac(ds_ptr obj_va) {
    Obj *obj = (obj_va != 0u) ? DS_PTR(Obj, obj_va) : NULL;
    FVec v;
    Vec3 off;
    Fx k;
    Fx qz;
    Fx qx;
    Fx sx;
    Fx sy;
    Fx sz;
    s64 t;
    u16 ang;
    u16 old;
    s32 s, c;

    v.x.v = DS_PTR(const Target, obj->tgt)->pos.x;
    v.z.v = DS_PTR(const Target, obj->tgt)->pos.z;
    v.y.v = DS_PTR(const Target, obj->tgt)->pos.y + 0x5000;
    t = (s64) v.z.v * v.z.v;
    t += (s64) v.x.v * v.x.v + (s64) v.y.v * v.y.v;
    t <<= 2;
    DS_MMIO_W16(0x040002B0u, 1);
    DS_MMIO_W64(0x040002B8u, t);
    while (DS_MMIO_R16(0x040002B0u) & 0x8000) {
    }
    qz = v.z;
    qx = v.x;
    ang = func_020985d8(qx.v, qz.v);
    if (obj->mode == 0) {
        obj->cur.v = ang;
    } else if (obj->mode == -1) {
        if (h_le(&obj->cur, ang)) {
            Half n;
            old = obj->cur.v;
            h_add(&n, old, obj->step);
            h_set(&obj->cur, n);
            if (obj->cur.v >= ang || obj->cur.v < old) {
                obj->mode = 0;
                obj->cur.v = ang;
            }
        } else {
            Half n;
            old = obj->cur.v;
            h_sub(&n, old, obj->step);
            h_set(&obj->cur, n);
            if (obj->cur.v < old && obj->cur.v > ang) {
                obj->mode = 0;
                obj->cur.v = ang;
            }
        }
    } else if (obj->mode == 1) {
        if (h_ge(&obj->cur, ang)) {
            Half n;
            old = obj->cur.v;
            h_sub(&n, old, obj->step);
            h_set(&obj->cur, n);
            if (obj->cur.v <= ang || obj->cur.v > old) {
                obj->mode = 0;
                obj->cur.v = ang;
            }
        } else {
            Half n;
            old = obj->cur.v;
            h_sub(&n, old, obj->step);
            h_set(&obj->cur, n);
            if (obj->cur.v > old && obj->cur.v < ang) {
                obj->mode = 0;
                obj->cur.v = ang;
            }
        }
    }
    k.v = 0x14000;
    sz = k;
    sy = k;
    sx = k;
    off.x = 0;
    off.y = 0;
    off.z = 0x1000;
    off.x = fxmul(off.x, sx.v);
    off.y = fxmul(off.y, sy.v);
    off.z = fxmul(off.z, sz.v);
    s = DS_FIELD_R(s16, DS_ADDR(data_020f88c4), ((u32)(obj->cur.v >> 4) << 1) << 1);
    c = DS_FIELD_R(s16, DS_ADDR(data_020f88c4), (((u32)(obj->cur.v >> 4) << 1) + 1u) << 1);
    off.y = 0xf000;
    {
        s32 nx;
        s32 nz;
        nx = fxmul(off.x, c) + fxmul(off.z, s);
        nz = fxmul(off.z, c);
        nz -= fxmul(off.x, s);
        off.x = nx;
        off.z = nz;
    }
    {
        Half n;
        Half hk;
        u16 old = obj->rot_y.v;
        set_rot_yo(obj, old, h_add_imm(&obj->cur, 0x8000, &hk, &n));
    }

    if (vec_ne(&obj->pos, &off)) {
        vec_set(&obj->pos, &off);
        obj->f49 = 1;
    }
    h_set(&obj->prev, obj->cur);
}
