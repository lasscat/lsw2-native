#include "ds_compat.h"
#include "game_protos.h"

typedef struct {
    s32 x;
    s32 y;
    s32 z;
} Vec3;

typedef struct {
    u16 v;
} Ang;

typedef struct {
    u16 angle;
    u8 pad2[6];
    s32 dist;
    s32 speed;
} Slot;

typedef struct {
    u8 pad0[0x24];
    u16 turn;
    u8 pad26[2];
    s32 mode;
} Mover;

typedef struct {
    u8 pad0[0x24];
    Vec3 pos;
    u8 pad30[0x15];
    u8 dirty;
    u8 pad46[6];
    s32 slot;
} Target;

static inline s16 SinIdx(const s16 *table, int idx) {
    return table[(idx >> 4) << 1];
}

static inline s16 CosIdx(const s16 *table, int idx) {
    return table[((idx >> 4) << 1) + 1];
}

enum {
    FX32_SHIFT = 0xc,
    FX32_HALF  = 0x800
};

static inline s32 FxMul(s32 x, s32 y) {
    return (s32)(((s64)x * y + FX32_HALF) >> FX32_SHIFT);
}

static inline Ang angAdd(s32 base, Ang d) {
    Ang r;
    r.v = (u16)(base + d.v);
    return r;
}

static inline u16 angAddTo(s32 base, Ang d) {
    return angAdd(base, d).v;
}

static inline s32 vec_ne(const Vec3 *a, const Vec3 *b) {
    if (a->x == b->x && a->y == b->y && a->z == b->z) {
        return 0;
    }
    return 1;
}

static inline void vec_set(Vec3 *d, const Vec3 *s) {
    if (d != s) {
        d->x = s->x;
        d->y = s->y;
        d->z = s->z;
    }
}

void func_020c0204(ds_ptr self_va, ds_ptr t_va, s32 scale) {
    Mover *self        = DS_PTR(Mover, self_va);
    Target *t          = DS_PTR(Target, t_va);
    const Vec3 *base_v = DS_PTR(const Vec3, DS_ADDR(data_020ff9b4));
    const s16 *table   = DS_PTR(const s16, DS_ADDR(data_020f88c4));
    Slot *slot         = DS_PTR(Slot, DS_ADDR(data_0210ecf4)) + t->slot;
    s32 angle          = slot->angle;
    s32 cs;
    s32 sn;
    Vec3 v;
    u32 turn;
    s32 dx;
    s32 dy;
    s32 dz;
    s32 nx;
    s32 ny;
    s32 nz;
    Vec3 np;

    v.x = base_v->x;
    v.y = base_v->y;
    v.z = base_v->z;
    cs  = CosIdx(table, angle);
    sn  = SinIdx(table, angle);

    switch (self->mode) {
        case 0:
            v.y = FxMul(cs, slot->dist);
            v.z = FxMul(sn, slot->dist);
            break;
        case 1:
            v.x = FxMul(cs, slot->dist);
            v.z = FxMul(sn, slot->dist);
            break;
        case 2:
            v.x = FxMul(cs, slot->dist);
            v.y = FxMul(sn, slot->dist);
            break;
    }
    turn        = (u32)self->turn;
    turn        = (u32)FxMul((s32)turn, scale);
    slot->angle = angAddTo(angle, (Ang){(u16)turn});
    slot->dist += FxMul(slot->speed, scale);
    dz   = FxMul(v.z, scale);
    dy   = FxMul(v.y, scale);
    dx   = FxMul(v.x, scale);
    nz   = t->pos.z + dz;
    ny   = t->pos.y + dy;
    nx   = t->pos.x + dx;
    np.x = nx;
    np.y = ny;
    np.z = nz;
    if (vec_ne(&t->pos, &np)) {
        vec_set(&t->pos, &np);
        t->dirty = 1;
    }
}
