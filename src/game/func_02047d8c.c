/* Converted from lsw2-cpp (func_02047d8c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct Ang {
    u16 v;
;

struct Flags {
    u16 flag_a : 1;
    u16 flag_b : 1;} Ang;

typedef struct V3 {
    s32 x;
    s32 y;
    s32 z;} V3;

// Partial interface: only the observed vtable slot is declared.
// Declarations only: the original vtable remains in the ROM data.
/* Lowered decl-only C++ vtable class EntityBase to DS_VCALL */

class Entity : public EntityBase {
public:
    u8 pad4[8];
    u16 type;
    u8 pad0e[0x52];
    s32 mtx[0x14];
    V3 pos;
    u8 pad0bc[0xe];
    Ang ang;
    u8 pad0cc[0x82];
    Flags flags;
    u8 pad150[0x32];
    u16 anim;
    u8 pad184[0x44a];
    u8 ctl[9];
    u8 f5d7;
    u8 pad5d8[0xdc];
    Ang turn;
};

typedef struct Obj {
    u8 pad0[4];
    ds_ptr ent;
    u8 pad8[4];
    u8 flag;
    u8 pad_d;
    u8 timer;} Obj;

static inline void ang_set(Ang *dst, Ang src) {
    dst->v = src.v;
}

static inline void ang_make_to(Ang *out, u16 v) {
    out->v = v;
}

static inline Ang ang_make(u16 v) {
    Ang r;
    r.v = v;
    return r;
}

static inline Ang *ctl_get(Ang *out, void *ctl) {
    func_0204a5bc(out, ctl);
    return out;
}

static inline void ang_half_diff_to(Ang *out, const Ang *a, Ang off, Ang b) {
    out->v = (s16) (u16) ((u16) (a->v + off.v) - b.v) / 2;
}

static inline Ang ang_add2(const Ang *a, Ang b) {
    return ang_make(a->v + b.v);
}

static inline void ang_add_to_n(Ang *out, const Ang *a, Ang b) {
    if (a) {
        out->v = a->v + b.v;
    }
}

void func_02047d8c(ds_ptr self_va) {
    Obj *self = (self_va != 0u) ? DS_PTR(Obj, self_va) : NULL;
    Entity *tgt;
    Ang a;
    Ang r;
    Ang b;
    Ang ang;
    Ang h;
    Ang k8;
    Ang k;
    s32 thr;
    s32 v[3];

    if (self->timer != 0) {
        self->timer--;
    }
    if (self->ent->flags.flag_b == 1) {
        u32 t = self->ent->anim;
        if (t >= 0x36 && t <= 0x3b) {
            self->ent->play(t + 6, 1, 1, 0);
        }
    }
    if (self->timer == 0) {
        func_02048038(self);
        a = self->ent->ang;
        if (func_0204a590(self->ent->ctl, &a)) {
            ang_add_to_n(&r, ctl_get(&b, self->ent->ctl), a);
            ang_set(&self->ent->turn, r);
        } else {
            tgt = 0;
            if (tgt != 0 && tgt->type == 0x10) {
                s32 dz, dy, dx;
                func_0200ad80(v, tgt->mtx);
                {
                    V3 *tp = &tgt->pos;
                    dz = self->ent->pos.z - tp->z;
                    dy = self->ent->pos.y - tp->y;
                    dx = self->ent->pos.x - tp->x;
                }
                func_02007f24(&thr, 0xa1cac083, 0x3febb645);
                if ((s32) (((s64) dx * v[0] + (s64) dy * v[1] + (s64) dz * v[2] + 0x800) >> 12) > thr) {
                    func_0201807c(&ang, self->ent, &tgt->pos, 0);
                    ang_set(&self->ent->turn, ang);
                    ang_make_to(&k8, 0x8000);
                    ang_half_diff_to(&h, &tgt->ang, k8, self->ent->turn);
                    ang_set(&self->ent->turn, ang_add2(&self->ent->turn, h));
                }
            }
        }
    }
    k.v = 0x1555;
    func_02018210(self->ent, self->ent->turn, k);
    func_0204a1c4(self->ent->ctl);
    func_0204a400(self->ent->ctl, self->ent, 5);
    if (self->ent->f5d7 != 0) {
        func_0204a544(self->ent->ctl, self->ent);
        self->flag |= 1;
    }
}

}
