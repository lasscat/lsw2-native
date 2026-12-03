/* Converted from lsw2-cpp (func_02012458) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct {
    s32 x;
    s32 y;
    s32 z;} Vec3;

typedef struct {
    u16 v;} Ang;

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

static inline void vec_add(Vec3 *o, const Vec3 *a, const Vec3 *b) {
    s32 z = a->z + b->z;
    s32 y = a->y + b->y;
    s32 x = a->x + b->x;
    o->x = x;
    o->y = y;
    o->z = z;
}

static inline int vec_ne(const Vec3 *a, const Vec3 *b) {
    if (a->x != b->x || a->y != b->y || a->z != b->z) {
        return 1;
    }
    return 0;
}

static inline void inner_set_pos(Inner *o, const Vec3 *p) {
    if (vec_ne(&o->pos, p)) {
        vec_set(&o->pos, p);
        o->dirty = 1;
    }
}

static inline s32 fxmul(s32 a, s32 b) {
    return (s32)(((s64)a * b + 0x800) >> 12);
}

static inline s32 ang_sin(u16 base, Ang off) {
    s32 i = ((u16)(base + off.v) >> 4) * 2;
    return *(s16 *)(DS_ADDR(data_020f88c4) + i * 2);
}

static inline s32 sin_idx(u16 a) {
    s32 i = (a >> 4) * 2;
    return *(s16 *)(DS_ADDR(data_020f88c4) + i * 2);
}

static inline s32 cos_idx(u16 a) {
    s32 i = (a >> 4) * 2;
    return *(s16 *)(DS_ADDR(data_020f88c4) + (i + 1) * 2);
}

static inline s32 ang_cos(u16 base, Ang off) {
    s32 i = ((u16)(base + off.v) >> 4) * 2;
    return *(s16 *)(DS_ADDR(data_020f88c4) + (i + 1) * 2);
}

static inline void cam_place(CamSet *c, u16 ang, const Vec3 *pos) {
    s32 dx;
    s32 dz;
    c->ang.b = 0x8000;
    c->ang.a = 0x8000;
    dx = fxmul(sin_idx(ang + 0x8000), 0x2000);
    dz = fxmul(cos_idx(ang + 0x8000), 0x2000);
    dz = pos->z + dz;
    c->v.y = pos->y + 0x5000;
    c->v.z = dz;
    c->v.x = pos->x + dx;
}
static inline void pair_set(Pair *p, u16 v) {
    p->b = v;
    p->a = v;
}

static inline void inner_upd(Inner *o, const Vec3 *p, int ne) {
    if (vec_ne(&o->pos, p)) {
        ne = 1;
    }
    if (ne) {
        vec_set(&o->pos, p);
        o->dirty = 1;
    }
}
static inline void inner_upd2(Inner *o, const Vec3 *p, int *ne) {
    if (o->pos.x != p->x || o->pos.y != p->y || o->pos.z != p->z) {
        *ne = 1;
    }
    if (*ne) {
        vec_set(&o->pos, p);
        o->dirty = 1;
    }
}
static inline void vec_ne_set(const Vec3 *a, const Vec3 *b, int *ne) {
    if (a->x != b->x || a->y != b->y || a->z != b->z) {
        *ne = 1;
    }
}
void func_02012458(ds_ptr this_va) {
    Obj *this = (this_va != 0u) ? DS_PTR(Obj, this_va) : NULL;
    CamSet cam;
    void *p;
    u16 a16;
    int dx;
    int dz;

    switch (this->f194) {
    case 0x800:
        this->f210 |= 1;
        this->f214 = 0x11;
        return;
    case 0x200000:
        break;
    default:
        return;
    }
    if (this->f1c4 == 0) {
        p = func_0205e80c(0x3a0, 3, 4);
        if (p != 0) {
            p = func_020bbfe8();
        }
        this->f1c4 = p;
        func_020bbeb0(this->f1c4, func_0205ab44(0x1150));
        func_020bbf78(this->f1c4, 0xf8c, func_0205ab58(0xf8c), 0);
        {
            ds_ptr tab;
            Inner *in;
            int ne;

            a16 = this->angle; ne = 0; pair_set(&cam.ang, 0x8000);
            {
                s32 i = ((u16)(a16 + 0x8000) >> 4) * 2;
                tab = DS_ADDR(data_020f88c4);
                dx = fxmul(*(s16 *)(tab + i * 2), 0x2000);
                dz = fxmul(*(s16 *)(tab + (i + 1) * 2), 0x2000);
            }
            dz = this->pos.z + dz;
            cam.v.y = this->pos.y + 0x5000;
            cam.v.z = dz;
            cam.v.x = this->pos.x + dx;
            in = this->f1c4; vec_ne_set(&in->pos, &cam.v, &ne); if (ne) { vec_set(&in->pos, &cam.v); in->dirty = 1; }
        }
        func_020bc4cc(this->f1c4, 1);
        if (this->f214 == 1) {
            this->b0 = 1;
            this->b1 = 0;
        }
    } else {
        this->f1c4->f39c = 1;
    }
}
