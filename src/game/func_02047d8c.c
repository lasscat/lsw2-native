/* Converted from lsw2-cpp (func_02047d8c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct {
    u16 v;
} Ang;

typedef struct {
    u16 flag_a : 1;
    u16 flag_b : 1;
} Flags;

typedef struct V3 {
    s32 x;
    s32 y;
    s32 z;
} V3;

/* Lowered decl-only C++ vtable class EntityBase to DS_VCALL. */
typedef struct Entity {
    u8 pad4[0xc];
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
} Entity;

typedef struct Obj {
    u8 pad0[4];
    ds_ptr ent;
    u8 pad8[4];
    u8 flag;
    u8 pad_d;
    u8 timer;
} Obj;

typedef void (*PlayFn)(ds_ptr self, s32 anim, s32 arg2, s32 arg3, s32 arg4);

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

static inline Ang *ctl_get(ds_ptr out_va, ds_ptr ctl_va) {
    func_0204a5bc(out_va, ctl_va);
    return DS_PTR(Ang, out_va);
}

static inline void ang_half_diff_to(Ang *out, const Ang *a, Ang off, Ang b) {
    out->v = (u16) (((s16) (u16) ((u16) (a->v + off.v) - b.v)) / 2);
}

static inline Ang ang_add2(const Ang *a, Ang b) {
    return ang_make((u16) (a->v + b.v));
}

static inline void ang_add_to_n(Ang *out, const Ang *a, Ang b) {
    if (a != NULL) {
        out->v = (u16) (a->v + b.v);
    }
}

void func_02047d8c(ds_ptr self_va) {
    Obj *self = (self_va != 0u) ? DS_PTR(Obj, self_va) : NULL;
    Entity *ent = DS_PTR(Entity, self->ent);
    ds_ptr ctl_va = ds_host_to_va(ent->ctl);
    Entity *tgt;
    ds_ptr mark    = ds_stack_mark();
    ds_ptr a_va    = ds_stack_alloc((u32) sizeof(Ang));
    ds_ptr b_va    = ds_stack_alloc((u32) sizeof(Ang));
    ds_ptr ang_va  = ds_stack_alloc((u32) sizeof(Ang));
    ds_ptr thr_va  = ds_stack_alloc((u32) sizeof(s32));
    ds_ptr v_va    = ds_stack_alloc((u32) (3 * sizeof(s32)));
    Ang *a   = DS_PTR(Ang, a_va);
    Ang *ang = DS_PTR(Ang, ang_va);
    s32 *thr = DS_PTR(s32, thr_va);
    s32 *v   = DS_PTR(s32, v_va);
    Ang r;
    Ang h;
    Ang k8;
    Ang k;

    ang->v = 0;
    *thr   = 0;

    if (self->timer != 0) {
        self->timer--;
    }
    if (ent->flags.flag_b == 1) {
        u16 t = ent->anim;
        if (t >= 0x36 && t <= 0x3b) {
            DS_VCALL(self->ent, 0x24, PlayFn, self->ent, (s32) t + 6, 1, 1, 0);
        }
    }
    if (self->timer == 0) {
        func_02048038(self_va);
        *a = ent->ang;
        if (func_0204a590(ctl_va, a_va) != 0u) {
            ang_add_to_n(&r, ctl_get(b_va, ctl_va), *a);
            ang_set(&ent->turn, r);
        } else {
            tgt = NULL;
            if (tgt != NULL && tgt->type == 0x10) {
                s32 dz;
                s32 dy;
                s32 dx;
                V3 *tp = &tgt->pos;
                union { u64 bits; f64 value; } kf;
                func_0200ad80(v_va, ds_host_to_va(tgt->mtx));
                dz = ent->pos.z - tp->z;
                dy = ent->pos.y - tp->y;
                dx = ent->pos.x - tp->x;
                kf.bits = 0x3febb645a1cac083ULL;
                func_02007f24(thr_va, kf.value);
                if ((s32) (((s64) dx * v[0] + (s64) dy * v[1] + (s64) dz * v[2] + 0x800) >> 12) > *thr) {
                    func_0201807c((s32) ang_va, (s32) self->ent, ds_host_to_va(tp), 0);
                    ang_set(&ent->turn, *ang);
                    ang_make_to(&k8, 0x8000);
                    ang_half_diff_to(&h, &tgt->ang, k8, ent->turn);
                    ang_set(&ent->turn, ang_add2(&ent->turn, h));
                }
            }
        }
    }
    k.v = 0x1555;
    func_02018210(self->ent, ent->turn.v, k.v);
    func_0204a1c4(ctl_va);
    func_0204a400(ctl_va, self->ent, 5);
    if (ent->f5d7 != 0) {
        func_0204a544(ctl_va, self->ent);
        self->flag |= 1;
    }
    ds_stack_restore(mark);
}
