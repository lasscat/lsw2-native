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
typedef s32 (*EntFn)(Ent *);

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
    u8 pad[0x20];
    u8 f20;} Info;

typedef struct {
    u8 pad[0x47A];
    u8 f47a;} Stage;

typedef struct {
    u8 pad[0x68];
    ds_ptr f68;} Global;

static inline void link_set(Link *l, Owner *owner) {
    Link *cur;
    Link **new_head;
    Link **p;

    new_head = (Link **) owner; if (owner != NULL) new_head = &owner->head;
    p        = l->head;
    if (p != NULL) {
        cur = *p;
        if (cur != l) {
            do {
                p   = &cur->next;
                cur = cur->next;
            } while (cur != l);
        }
        *p = l->next;
    }
    if (new_head != NULL) {
        l->head   = new_head;
        l->next   = *new_head;
        *new_head = l;
    } else {
        l->head = NULL;
        l->next = NULL;
    }
}

static inline Ent *link_owner(Link *l) {
    Ent *e = (Ent *) l->head; if (e != NULL) e = (Ent *) ((u8 *) e - 4); return e;
}

static inline Ang ang_plus(const Ang *a, Ang o) { Ang r; r.v = a->v + o.v; return r; }
static inline void ang_plus_to(Ang *r, const Ang *a, Ang o) { r->v = a->v + o.v; }
static inline void ang_set(Ang *d, Ang s) { d->v = s.v; }
static inline s16 ang_sub(u16 a, Ang b) { return (s16) (u16) (a - b.v); }
static inline void ent_set_rot(Ent *e, Ang r) {
    if (e->rot_y.v != r.v) { e->rot_y.v = r.v; e->rot_dirty = 1; }
}
static inline void ang_lerp(Ang *out, Ang cur, u16 to) { out->v = (s16) cur.v + (s16) (u16) (to - cur.v) / 2; }
static inline s32 ent_kind(Ent *e) { return e->vt[0x44 / 4](e); }
static inline void ang_init(Ang *d, u16 v) { d->v = v; }

void func_02045cf0(ds_ptr self_va) {
    Obj *self = (self_va != 0u) ? DS_PTR(Obj, self_va) : NULL;
    Ent *a; Ent *b; Ent *c; Ang ang; Ang t; Ang d; Info *info; s32 diff; s32 kind;
    ang = self->f4->rot_y;
    if (func_0204a590(self->f4->f5ce, &ang.v)) { func_0204a5bc(&d, self->f4->f5ce); ang_set(&ang, ang_plus(&ang, d)); }
    info = NULL;
    if (self->f4->f6ec != 0xFA) info = func_0208dad8(self->f4->f6ec);
    kind = 0; if (info != NULL) kind = info->f20;
    func_02007914(self->f4, ang, kind, 2, &a, &b, &c);
    if (!func_0204a880(self->f4->f5ce)) {
        if (b != func_0202cb44(self->f4->f5e0)) b = NULL;
        if (c != func_0202cb44(self->f4->f5e0)) c = func_0202cb44(self->f4->f5e0);
    }
    if (self->f4->f6c3 == 0xD && !(self->f4->f6c4 & 2)) b = NULL;
    if (self->f4->f6ec == 0x72 && b != NULL) {
        Ent *tgt = b;
        if (tgt->fc == 2 && tgt->f180 == 0 && (tgt->f8 & 0x10000000) != 0x10000000 && ent_kind(tgt) != 8) {
            void *job = func_0205e80c(0x14, 1, 4);
            if (job != NULL) job = func_02046394(job, self->f4, tgt);
            func_0202c1a8(self->f4->f5e0, job); self->fC |= 1; return;
        }
        if (b->fc != 1) c = b;
        b = NULL;
    }
    if (a != NULL && b == NULL) {
        Ang lim; Ang hs; Ang half; Ang n1;
        func_0201811c(&t, self->f4, a, 0);
        diff = ang_sub(t.v, a->rot_y); if (diff < 0) diff = -diff;
        ang_init(&lim, 0x2000);
        if (diff > ang_sub(0x8000, lim)) {
            ang_init(&half, 0x8000);
            ang_plus_to(&hs, &a->rot_y, half);
            ang_set(&self->f4->f6b4, hs);
            ang_lerp(&n1, self->f4->rot_y, self->f4->f6b4.v);
            ent_set_rot(self->f4, n1);
            if (ang_sub(a->rot_y.v, t) > 0) func_02004b78(self->f4, 0xE); else func_02004b78(self->f4, 0xF);
            self->fC |= 1; return;
        }
    }
    if (b != NULL) {
        Ang t2; Ang n2;
        link_set(&self->link, (Owner *) b);
        func_0201811c(&t2, self->f4, link_owner(&self->link), 0);
        ang_set(&self->f4->f6b4, t2);
        ang_lerp(&n2, self->f4->rot_y, self->f4->f6b4.v);
        ent_set_rot(self->f4, n2);
        func_0200c834(self->f4, 5); func_0200c834(self->f4, 4);
    } else {
        Ang t3; Ang n3;
        self->fE = 8;
        if (self->f4->f6c4 & 2) { func_02004b78(self->f4, 0x1D); self->fC |= 1; return; }
        if (c != NULL) {
            link_set(&self->link, (Owner *) c);
            if (DS_GLOBAL(Global, data_0210930c).f68->f47a != 0x11) {
                func_0201811c(&t3, self->f4, link_owner(&self->link), 0);
                ang_set(&self->f4->f6b4, t3);
            }
        } else { ang_set(&self->f4->f6b4, ang); }
        ang_lerp(&n3, self->f4->rot_y, self->f4->f6b4.v);
        ent_set_rot(self->f4, n3);
    }
    self->f4->f1a8 |= 2;
}
