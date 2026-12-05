/* Converted from lsw2-cpp (func_020a0c9c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct {
    s32 x;
    s32 y;
    s32 z;} Vec3;

typedef struct {
    u16 v;} Ang;

typedef struct {
    u8 pad0[0x28];
    Vec3 pos;
    u8 pad1[0x49 - 0x34];
    u8 f49;
    u8 pad2[0x1d0 - 0x4a];
    ds_ptr tgt;
    u8 pad3[0x250 - 0x1d4];
    Vec3 off;
    u8 pad4[0x324 - 0x25c];
    s32 f324;} Obj;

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

static inline Ang ang_make(u16 v) {
    Ang a;
    a.v = v;
    return a;
}

static inline u16 ang_addv(u16 a, Ang b) {
    return a + b.v;
}

static inline s64 dist2_xz(s32 ax, s32 az, s32 bx, s32 bz) {
    s64 t;

    bx = ax - bx;
    bz = az - bz;
    t = (s64) bx * bx;
    t += (s64) bz * bz;
    return t;
}

static inline void vec_rot_y(Vec3 *out, Vec3 *in, u16 angle) {
    s32 s, c, x, z, nx, nz, t;

    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
    s = DS_PTR(s16, DS_ADDR(data_020f88c4))[(angle >> 4) * 2];
    c = DS_PTR(s16, DS_ADDR(data_020f88c4))[(angle >> 4) * 2 + 1];
    x = out->x;
    z = out->z;
    t  = (s32) (((s64) x * s + 0x800) >> 12);
    nx = (s32) (((s64) x * c + 0x800) >> 12) + (s32) (((s64) z * s + 0x800) >> 12);
    nz = (s32) (((s64) z * c + 0x800) >> 12) - t;
    out->x = nx;
    out->z = nz;
}

void func_020a0c9c(ds_ptr self_va) {
    Obj *self = (self_va != 0u) ? DS_PTR(Obj, self_va) : NULL;
    ds_ptr mark = ds_stack_mark();
    ds_ptr v_va = ds_stack_alloc((u32) sizeof(Vec3));
    Vec3 *v = DS_PTR(Vec3, v_va);
    ds_ptr w_va = ds_stack_alloc((u32) sizeof(Vec3));
    Vec3 *w = DS_PTR(Vec3, w_va);
    Vec3 pos;
    s64 t;

    if (self->tgt == 0u) {
        ds_stack_restore(mark);
        return;
    }
    v->x = 0;
    v->y = 0;
    v->z = 0;
    func_020aa794(self_va, v_va);
    pos.x = self->pos.x;
    pos.y = self->pos.y;
    pos.z = self->pos.z;
    t = dist2_xz(pos.x, pos.z, v->x, v->z);
    t <<= 2;
    DS_MMIO_W16(0x040002B0u, 1);
    DS_MMIO_W64(0x040002B8u, t);
    while (DS_MMIO_R16(0x040002B0u) & 0x8000) {
    }
    vec_set(&pos, &self->off);
    {
        Ang h;

        h = ang_make(0x8000);
        vec_rot_y(&pos, &pos, ang_addv(DS_FIELD_R(u16, self->tgt, 0xcau), h));
    }
    pos.x += v->x;
    pos.y += v->y;
    pos.z += v->z;
    if (vec_ne(&self->pos, &pos)) {
        vec_set(&self->pos, &pos);
        self->f49 = 1;
    }
    w->x = v->x;
    w->y = v->y;
    w->z = v->z;
    w->y += self->f324;
    func_020a019c(self_va, w_va);
    ds_stack_restore(mark);
}
