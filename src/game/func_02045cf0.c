/* Converted from lsw2-cpp (func_02045cf0) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct {
    u16 v;} Ang;

typedef struct Link {
    ds_ptr head;
    ds_ptr next;} Link;

typedef struct Owner {
    u32 f0;
    ds_ptr head;} Owner;

typedef struct Ent Ent;
typedef s32 (*EntFn)(ds_ptr);

typedef struct Ent {
    ds_ptr vt;
    ds_ptr head;
    u32 f8;
    u16 fc;
    u8 padE[0xCA - 0xE];
    Ang rot_y;
    u8 padCC[0xD0 - 0xCC];
    u8 rot_dirty;
    u8 padD1[0x180 - 0xD1];
    u16 f180;
    u8 pad182[0x1A8 - 0x182];
    u16 f1a8;
    u8 pad1AA[0x5CE - 0x1AA];
    u8 f5ce[0x5E0 - 0x5CE];
    u8 f5e0[0x6B4 - 0x5E0];
    Ang f6b4;
    u8 pad6B6[0x6C3 - 0x6B6];
    u8 f6c3;
    u8 f6c4;
    u8 pad6C5[0x6EC - 0x6C5];
    u16 f6ec;} Ent;

typedef struct Obj {
    u8 pad0[4];
    ds_ptr f4;
    u8 pad8[4];
    u8 fC;
    u8 fD;
    u8 fE;
    u8 padF[5];
    Link link;} Obj;

typedef struct {
    u8 pad[0x47A];
    u8 f47a;} Info;

typedef struct {
    u8 pad[0x68];
    ds_ptr f68;} Global;

typedef struct {
    u8 pad[0x20];
    u8 f20;} Info2;

/* DS-linked-list splice. All node pointers are DS virtual addresses. */
static inline void link_set(ds_ptr l, ds_ptr owner) {
    ds_ptr cur;
    ds_ptr new_head;
    ds_ptr p;

    new_head = owner; if (owner != 0) new_head = (u32)owner + 4;
    p = DS_FIELD_R(ds_ptr, l, 0);
    if (p != 0) {
        cur = DS_FIELD_R(ds_ptr, p, 0);
        if (cur != l) {
            do {
                p   = (u32)cur + 4;
                cur = DS_FIELD_R(ds_ptr, cur, 4);
            } while (cur != l);
        }
        DS_FIELD_W(ds_ptr, p, 0, DS_FIELD_R(ds_ptr, l, 4));
    }
    if (new_head != 0) {
        DS_FIELD_W(ds_ptr, l, 0, new_head);
        DS_FIELD_W(ds_ptr, l, 4, DS_FIELD_R(ds_ptr, new_head, 0));
        DS_FIELD_W(ds_ptr, new_head, 0, l);
    } else {
        DS_FIELD_W(ds_ptr, l, 0, 0);
        DS_FIELD_W(ds_ptr, l, 4, 0);
    }
}

static inline ds_ptr link_owner(ds_ptr l) {
    ds_ptr e = DS_FIELD_R(ds_ptr, l, 0);
    if (e != 0) e = (u32)e - 4;
    return e;
}

static inline Ang ang_plus(const Ang *a, Ang o) { Ang r; r.v = (u16)(a->v + o.v); return r; }
static inline void ang_plus_to(Ang *r, const Ang *a, Ang o) { r->v = (u16)(a->v + o.v); }
static inline void ang_set(Ang *d, Ang s) { d->v = s.v; }
static inline s16 ang_sub(u16 a, Ang b) { return (s16) (u16) (a - b.v); }
static inline void ent_set_rot(ds_ptr e, Ang r) {
    if (DS_FIELD_R(u16, e, 0xCA) != r.v) {
        DS_FIELD_W(u16, e, 0xCA, r.v);
        DS_FIELD_W(u8, e, 0xD0, 1);
    }
}
static inline void ang_lerp(Ang *out, Ang cur, u16 to) { out->v = (u16)((s16)cur.v + (s16)(u16)(to - cur.v) / 2); }
static inline s32 ent_kind(ds_ptr e) {
    ds_ptr fn = DS_FIELD_R(ds_ptr, DS_FIELD_R(ds_ptr, e, 0), 0x44);
    return DS_ICALL(fn, EntFn, e);
}
static inline void ang_init(Ang *d, u16 v) { d->v = v; }

void func_02045cf0(ds_ptr self_va) {
    Obj *self = (self_va != 0u) ? DS_PTR(Obj, self_va) : NULL;
    ds_ptr a; ds_ptr b; ds_ptr c; ds_ptr info; ds_ptr job;
    ds_ptr ang_slot; ds_ptr d_slot; ds_ptr t_slot; ds_ptr t2_slot; ds_ptr t3_slot;
    ds_ptr a_slot; ds_ptr b_slot; ds_ptr c_slot;
    Ang *ang; Ang *d; Ang *t; Ang *t2; Ang *t3;
    Ang lim; Ang hs; Ang half; Ang n1; Ang cr; Ang ar;
    Ang nv2; Ang nv3;
    s32 diff; s32 kind;
    ds_ptr mark = ds_stack_mark();

    ang_slot = ds_stack_alloc(sizeof(Ang));
    d_slot   = ds_stack_alloc(sizeof(Ang));
    t_slot   = ds_stack_alloc(sizeof(Ang));
    t2_slot  = ds_stack_alloc(sizeof(Ang));
    t3_slot  = ds_stack_alloc(sizeof(Ang));
    a_slot   = ds_stack_alloc(sizeof(ds_ptr));
    b_slot   = ds_stack_alloc(sizeof(ds_ptr));
    c_slot   = ds_stack_alloc(sizeof(ds_ptr));
    ang = DS_PTR(Ang, ang_slot);
    d   = DS_PTR(Ang, d_slot);
    t   = DS_PTR(Ang, t_slot);
    t2  = DS_PTR(Ang, t2_slot);
    t3  = DS_PTR(Ang, t3_slot);

    ang->v = DS_FIELD_R(u16, self->f4, 0xCA);
    if (func_0204a590((u32)self->f4 + 0x5CE, ang_slot) != 0u) {
        func_0204a5bc(d_slot, (u32)self->f4 + 0x5CE);
        ang_set(ang, ang_plus(ang, *d));
    }
    info = 0;
    if (DS_FIELD_R(u16, self->f4, 0x6EC) != 0xFA) info = func_0208dad8(DS_FIELD_R(u16, self->f4, 0x6EC));
    kind = 0; if (info != 0) kind = DS_FIELD_R(u8, info, 0x47A);
    func_02007914(self->f4, (s32)ang->v, kind, 2, a_slot, b_slot, c_slot);
    a = DS_FIELD_R(ds_ptr, a_slot, 0);
    b = DS_FIELD_R(ds_ptr, b_slot, 0);
    c = DS_FIELD_R(ds_ptr, c_slot, 0);
    if (func_0204a880((u32)self->f4 + 0x5CE) == 0) {
        if (b != (ds_ptr)func_0202cb44((u32)self->f4 + 0x5E0)) b = 0;
        if (c != (ds_ptr)func_0202cb44((u32)self->f4 + 0x5E0)) c = (ds_ptr)func_0202cb44((u32)self->f4 + 0x5E0);
    }
    if (DS_FIELD_R(u8, self->f4, 0x6C3) == 0xD && !(DS_FIELD_R(u8, self->f4, 0x6C4) & 2)) b = 0;
    if (DS_FIELD_R(u16, self->f4, 0x6EC) == 0x72 && b != 0) {
        ds_ptr tgt = b;
        if (DS_FIELD_R(u16, tgt, 0xC) == 2 && DS_FIELD_R(u16, tgt, 0x180) == 0 &&
            (DS_FIELD_R(u32, tgt, 8) & 0x10000000u) != 0x10000000u && ent_kind(tgt) != 8) {
            job = func_0205e80c(0x14, 1, 4);
            if (job != 0) func_02046394(job, (s32)self->f4, (s32)tgt);
            func_0202c1a8((s32)((u32)self->f4 + 0x5E0), (s32)job);
            self->fC = (u8)(self->fC | 1);
            ds_stack_restore(mark);
            return;
        }
        if (DS_FIELD_R(u16, b, 0xC) != 1) c = b;
        b = 0;
    }
    if (a != 0 && b == 0) {
        func_0201811c(t_slot, self->f4, a, 0);
        ar.v = DS_FIELD_R(u16, a, 0xCA);
        diff = ang_sub(t->v, ar); if (diff < 0) diff = -diff;
        ang_init(&lim, 0x2000);
        if (diff > ang_sub(0x8000, lim)) {
            ang_init(&half, 0x8000);
            cr.v = DS_FIELD_R(u16, a, 0xCA);
            ang_plus_to(&hs, &cr, half);
            DS_FIELD_W(u16, self->f4, 0x6B4, hs.v);
            cr.v = DS_FIELD_R(u16, self->f4, 0xCA);
            ang_lerp(&n1, cr, DS_FIELD_R(u16, self->f4, 0x6B4));
            ent_set_rot(self->f4, n1);
            if (ang_sub(DS_FIELD_R(u16, a, 0xCA), *t) > 0) func_02004b78(self->f4, 0xE); else func_02004b78(self->f4, 0xF);
            self->fC = (u8)(self->fC | 1);
            ds_stack_restore(mark);
            return;
        }
    }
    if (b != 0) {
        link_set((u32)self_va + 0x14, b);
        func_0201811c(t2_slot, self->f4, link_owner((u32)self_va + 0x14), 0);
        DS_FIELD_W(u16, self->f4, 0x6B4, t2->v);
        cr.v = DS_FIELD_R(u16, self->f4, 0xCA);
        ang_lerp(&nv2, cr, DS_FIELD_R(u16, self->f4, 0x6B4));
        ent_set_rot(self->f4, nv2);
        game_actor_clear_slot_flag((s32)self->f4, 5); game_actor_clear_slot_flag((s32)self->f4, 4);
    } else {
        self->fE = 8;
        if (DS_FIELD_R(u8, self->f4, 0x6C4) & 2) {
            func_02004b78(self->f4, 0x1D);
            self->fC = (u8)(self->fC | 1);
            ds_stack_restore(mark);
            return;
        }
        if (c != 0) {
            link_set((u32)self_va + 0x14, c);
            if (DS_FIELD_R(u8, DS_FIELD_R(ds_ptr, DS_ADDR(data_0210930c), 0x68), 0x47A) != 0x11) {
                func_0201811c(t3_slot, self->f4, link_owner((u32)self_va + 0x14), 0);
                DS_FIELD_W(u16, self->f4, 0x6B4, t3->v);
            }
        } else { DS_FIELD_W(u16, self->f4, 0x6B4, ang->v); }
        cr.v = DS_FIELD_R(u16, self->f4, 0xCA);
        ang_lerp(&nv3, cr, DS_FIELD_R(u16, self->f4, 0x6B4));
        ent_set_rot(self->f4, nv3);
    }
    DS_FIELD_W(u16, self->f4, 0x1A8, (u16)(DS_FIELD_R(u16, self->f4, 0x1A8) | 2));
    ds_stack_restore(mark);
}
