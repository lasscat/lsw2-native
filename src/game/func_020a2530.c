/* Converted from lsw2-cpp (func_020a2530) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct {
    s32 x;
    s32 y;
    s32 z;} Vec3;

typedef struct {
    s32 v;} Fx;

typedef struct {
    u8 pad0[0x28];
    Vec3 pos;
    u8 pad1[0x49 - 0x34];
    u8 f49;
    u8 pad2[0x1d0 - 0x4a];
    ds_ptr f1d0;
    u8 pad3[0x280 - 0x1d4];
    Fx f280;
    s32 f284;
    s32 f288;
    s32 f28c;
    u8 f290;
    u8 f291;
    u8 f292;} Obj;

static inline s32 fx_mul(s32 a, s32 b) {
    return (s32) (((s64) a * b + 0x800) >> 12);
}

static inline s32 fx_mul_p(s32 a, const Fx *b) {
    return (s32) (((s64) a * b->v + 0x800) >> 12);
}

static inline void vec_set(Vec3 *d, const Vec3 *s) {
    if (d != s) {
        d->x = s->x;
        d->y = s->y;
        d->z = s->z;
    }
}

static inline s32 vec_ne(const Vec3 *a, const Vec3 *b) {
    if (a->x != b->x || a->y != b->y || a->z != b->z) {
        return 1;
    }
    return 0;
}

static inline void vec_sub(Vec3 *d, const Vec3 *a, const Vec3 *b) {
    s32 z = a->z - b->z;
    s32 y = a->y - b->y;
    s32 x = a->x - b->x;

    d->x = x;
    d->y = y;
    d->z = z;
}

static inline void vec_add(Vec3 *d, const Vec3 *a, const Vec3 *b) {
    s32 z = a->z + b->z;
    s32 y = a->y + b->y;
    s32 x = a->x + b->x;

    d->x = x;
    d->y = y;
    d->z = z;
}

static inline s32 vec_mag(const Vec3 *v) {
    s64 t = (s64) v->x * v->x;
    t += (s64) v->y * v->y;
    t += (s64) v->z * v->z;
    DS_MMIO_W16(0x040002B0u, 1);
    DS_MMIO_W64(0x040002B8u, t << 2);
    while (DS_MMIO_R16(0x040002B0u) & 0x8000) {
    }
    return (s32) (DS_MMIO_R32(0x040002B4u) + 1) >> 1;
}

static inline void vec_normalize(Vec3 *d, const Vec3 *s) {
    s64 t;
    s32 sqrt;
    s64 div;

    t = (s64) s->x * s->x;
    t += (s64) s->y * s->y;
    t += (s64) s->z * s->z;

    DS_MMIO_W16(0x04000280u, 2);
    DS_MMIO_W64(0x04000290u, 1LL << 56);
    DS_MMIO_W64(0x04000298u, t);

    DS_MMIO_W16(0x040002B0u, 1);
    DS_MMIO_W64(0x040002B8u, t << 2);

    while (DS_MMIO_R16(0x040002B0u) & 0x8000) {
    }
    sqrt = (s32) DS_MMIO_R32(0x040002B4u);

    while (DS_MMIO_R16(0x04000280u) & 0x8000) {
    }
    div = (s64) DS_MMIO_R64(0x040002A0u);

    div *= sqrt;

    d->x = (s32) ((div * s->x + (1LL << 44)) >> 45);
    d->y = (s32) ((div * s->y + (1LL << 44)) >> 45);
    d->z = (s32) ((div * s->z + (1LL << 44)) >> 45);
}

static inline void vec_scale(Vec3 *v, const Fx *s) {
    Fx x, y, z;

    x    = *s;
    v->x = fx_mul_p(v->x, &x);
    y    = *s;
    v->y = fx_mul_p(v->y, &y);
    z    = *s;
    v->z = fx_mul_p(v->z, &z);
}

static inline void obj_set_pos(Obj *obj, const Vec3 *p) {
    if (vec_ne(&obj->pos, p)) {
        vec_set(&obj->pos, p);
        obj->f49 = 1;
    }
}

static inline void obj_set_y(Obj *obj, const Fx *y) {
    Fx t = *y;

    if (obj->pos.y != t.v) {
        obj->pos.y = t.v;
        obj->f49   = 1;
    }
}

void func_020a2530(ds_ptr obj_va) {
    Obj *obj = (obj_va != 0u) ? DS_PTR(Obj, obj_va) : NULL;
    Vec3 tgt;
    Vec3 diff;
    Vec3 dirA;
    Vec3 dirB;
    Vec3 npA;
    Vec3 npB;
    Fx oldYA;
    Fx oldYB;
    Fx kA;
    Fx kB;
    s32 len;
    s32 range;
    s32 d;
    s32 x, y, z;

    if (obj->f290 == 0 || obj->f1d0 == NULL) {
        return;
    }
    tgt.x = 0;
    tgt.y = 0;
    tgt.z = 0;
    func_020aa794(obj, &tgt);
    diff.z = obj->pos.z - tgt.z;
    diff.y = obj->pos.y - tgt.y;
    diff.x = obj->pos.x - tgt.x;
    len = vec_mag(&diff);
    if (len > obj->f284) {
        dirA.x = x = diff.x;
        dirA.y = y = diff.y;
        dirA.z = z = diff.z;
        if (x == 0 && y == 0 && z == 0) {
            vec_set(&dirA, DS_ADDR(data_020ff9b4));
        } else {
            vec_normalize(&dirA, &dirA);
        }
        len = vec_mag(&diff);
        if (len - obj->f284 > obj->f288 - obj->f284) {
            d = obj->f288 - obj->f284;
        } else {
            d = len - obj->f284;
        }
        kA.v = fx_mul(obj->f280.v, FX_Div(d, obj->f288 - obj->f284));
        vec_scale(&dirA, &kA);
        y = obj->pos.y;
        oldYA.v = y;
        vec_sub(&npA, &obj->pos, &dirA);
        obj_set_pos(obj, &npA);
        if (obj->f292) {
            obj_set_y(obj, &oldYA);
        }
        func_020a9634(obj, &obj->pos);
    } else if (len < obj->f284) {
        if (obj->f291 == 0) {
            return;
        }
        dirB.x = x = diff.x;
        dirB.y = y = diff.y;
        dirB.z = z = diff.z;
        if (x == 0 && y == 0 && z == 0) {
            vec_set(&dirB, DS_ADDR(data_020ff9b4));
        } else {
            vec_normalize(&dirB, &dirB);
        }
        d     = vec_mag(&diff) - obj->f28c;
        range = obj->f284 - obj->f28c;
        if (d <= 0) {
            vec_scale(&dirB, &obj->f280);
        } else {
            kB.v = fx_mul(obj->f280.v, FX_Div(range - d, range));
            vec_scale(&dirB, &kB);
        }
        oldYB.v = obj->pos.y;
        vec_add(&npB, &obj->pos, &dirB);
        obj_set_pos(obj, &npB);
        if (obj->f292) {
            obj_set_y(obj, &oldYB);
        }
        func_020a9634(obj, &obj->pos);
    }
}
