/* Converted from lsw2-cpp (func_02012458) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct {
    s32 x;
    s32 y;
    s32 z;} Vec3;

typedef struct {
    u16 a;
    u16 b;} Pair;

typedef struct {
    u8 pad0[0x24];
    Vec3 pos;
    u8 pad1[0x45 - 0x30];
    u8 dirty;
    u8 pad2[0x39c - 0x46];
    u8 f39c;} Inner;

typedef struct {
    u8 pad0[0xb0];
    Vec3 pos;
    u8 pad1[0xca - 0xbc];
    u16 angle;
    u8 pad2[0x14e - 0xcc];
    u16 b0 : 1;
    u16 b1 : 1;
    u16 rest : 14;
    u8 pad3[0x194 - 0x150];
    u32 f194;
    u8 pad4[0x1c4 - 0x198];
    ds_ptr f1c4;
    u8 pad5[0x210 - 0x1c8];
    u16 f210;
    u8 pad6[2];
    u8 f214;} Obj;

typedef struct {
    Pair ang;
    Vec3 v;} CamSet;

static inline void vec_set(Vec3 *d, const Vec3 *s) {
    if (d != s) {
        d->x = s->x;
        d->y = s->y;
        d->z = s->z;
    }
}

static inline s32 fxmul(s32 a, s32 b) {
    return (s32)(((s64)a * b + 0x800) >> 12);
}

static inline void pair_set(Pair *p, u16 v) {
    p->b = v;
    p->a = v;
}

static inline void vec_ne_set(const Vec3 *a, const Vec3 *b, int *ne) {
    if (a->x != b->x || a->y != b->y || a->z != b->z) {
        *ne = 1;
    }
}
void func_02012458(ds_ptr self_va, ds_ptr other) {
    Obj *self = (self_va != 0u) ? DS_PTR(Obj, self_va) : NULL;
    CamSet cam;
    ds_ptr p;
    u16 a16;
    s32 dx;
    s32 dz;
    (void)other;

    switch (self->f194) {
    case 0x800:
        self->f210 |= 1;
        self->f214 = 0x11;
        return;
    case 0x200000:
        break;
    default:
        return;
    }
    if (self->f1c4 == 0u) {
        p = func_0205e80c(0x3a0, 3, 4);
        if (p != 0u) {
            p = func_020bbfe8(p);
        }
        self->f1c4 = p;
        func_020bbeb0(self->f1c4, func_0205ab44(0x1150));
        func_020bbf78(self->f1c4, 0xf8c, (s32)func_0205ab58(0xf8c), 0);
        {
            ds_ptr tab;
            Inner *in;
            int ne;

            a16 = self->angle; ne = 0; pair_set(&cam.ang, 0x8000);
            {
                s32 i = ((u16)(a16 + 0x8000) >> 4) * 2;
                tab = DS_ADDR(data_020f88c4);
                dx = fxmul(DS_FIELD_R(s16, tab, (u32)(i * 2)), 0x2000);
                dz = fxmul(DS_FIELD_R(s16, tab, (u32)((i + 1) * 2)), 0x2000);
            }
            dz = self->pos.z + dz;
            cam.v.y = self->pos.y + 0x5000;
            cam.v.z = dz;
            cam.v.x = self->pos.x + dx;
            in = DS_PTR(Inner, self->f1c4);
            vec_ne_set(&in->pos, &cam.v, &ne);
            if (ne) {
                vec_set(&in->pos, &cam.v);
                in->dirty = 1;
            }
        }
        func_020bc4cc(self->f1c4, 1);
        if (self->f214 == 1) {
            self->b0 = 1;
            self->b1 = 0;
        }
    } else {
        DS_FIELD_W(u8, self->f1c4, 0x39c, 1);
    }
}
