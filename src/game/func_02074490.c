/* Converted from lsw2-cpp (func_02074490) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct { s32 x, y, z; } Vec3;

typedef struct { s32 v; } Fx;
typedef struct { Fx x, y, z; } FxVec;
typedef struct Obj {
    u8 pad0[0x60];
    Vec3 home;
    u8 pad1[0x8c - 0x6c];
    u8 mtx[0xb0 - 0x8c];
    Vec3 pos;
    FxVec scale;
    u8 mtx2[0xd0 - 0xc8];
    u8 dirty;
    u8 changed;} Obj;

typedef struct Mgr {
    u8 pad0[0x98];
    ds_ptr objs[2];
    u16 active[2];
    u16 timer[2];} Mgr;

static inline s32 fx_mul(s32 a, s32 b) {
    return (s32) (((s64) a * b + 0x800) >> 12);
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

static inline s32 out_range(s32 v) {
    s32 r = 1;
    if (v >= -0x32000 && v <= 0x32000) {
        r = 0;
    }
    return r;
}

typedef enum { IN_Z = 0x6a0 } InZ;

void func_02074490(ds_ptr arg0_va) {
    Mgr *arg0 = DS_PTR(Mgr, arg0_va);
    ds_ptr locals_mark = ds_stack_mark();
    ds_ptr in_va = ds_stack_alloc((u32)sizeof(Vec3));
    ds_ptr pos_va = ds_stack_alloc((u32)sizeof(Vec3));
    Vec3 *in = DS_PTR(Vec3, in_va);
    Vec3 *pos = DS_PTR(Vec3, pos_va);
    Obj *o;
    InZ z;
    u32 i;
    Vec3 *p;

    for (i = 0; i < 2; i++) {
        if (arg0->active[i] != 0) {
            in->x = DS_GLOBAL(s32, data_020ff9a8);
            in->y = DS_GLOBAL(s32, data_020ff9a8);
            z = IN_Z;
            o = DS_PTR(Obj, arg0->objs[i]);
            p = pos;

            if (o->dirty != 0) {
                o->changed = 1;
                o->dirty = 0;
                func_01ffa6f8(ds_host_to_va(o->mtx), ds_host_to_va(o->mtx2));
            }

            in->z = z;
            func_01ffa958(pos_va, ds_host_to_va(o->mtx), in_va);

            if (o->scale.x.v != 0x1000 || o->scale.y.v != 0x1000 || o->scale.z.v != 0x1000) {
                Fx sz, sy, sx;

                sx = o->scale.x;
                pos->x = fx_mul(pos->x, sx.v);
                sy = o->scale.y;
                pos->y = fx_mul(pos->y, sy.v);
                sz = o->scale.z;
                pos->z = fx_mul(pos->z, sz.v);
            }

            pos->x += o->pos.x;
            pos->y += o->pos.y;
            pos->z += o->pos.z;

            o = DS_PTR(Obj, arg0->objs[i]);
            if (vec_ne(&o->pos, pos)) {
                vec_set(&o->pos, p);
                o->changed = 1;
            }
            if (out_range(DS_PTR(Obj, arg0->objs[i])->pos.x)) {
                arg0->active[i] = 0;
                vec_set(&DS_PTR(Obj, arg0->objs[i])->home, DS_PTR(Vec3, DS_ADDR(data_020ff9b4)));
                arg0->timer[i] = (u16) func_02062a7c(0x3c, 0xf0);
            }
        } else {
            arg0->timer[i]--;
            if (arg0->timer[i] == 0) {
                arg0->active[i] = 1;
                func_02074704(arg0_va, (s32) i);
            }
        }
    }
    ds_stack_restore(locals_mark);
}
