/* Converted from lsw2-cpp (func_02045990) for lsw2-native (32-bit NDS Virtual Arena). */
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

typedef struct Ent {
    u8 pad0[0xCA];
    Ang heading;
    u8 padCC[4];
    u8 fD0;
    u8 padD1[0x1A8 - 0xD1];
    u16 f1A8;
    u8 pad1AA[0x5CE - 0x1AA];
    u8 f5CE[0x5E0 - 0x5CE];
    u8 f5E0[0x6B4 - 0x5E0];
    Ang target;
    u8 pad6B6[0x6C3 - 0x6B6];
    u8 f6C3;
    u8 f6C4;
    u8 pad6C5[0x6EC - 0x6C5];
    u16 f6EC;} Ent;

typedef struct Obj {
    u8 pad0[4];
    ds_ptr f4;
    u8 pad8[4];
    u8 fC;
    u8 fD;
    u8 padE[6];
    Link link;} Obj;

typedef struct Info {
    u8 pad0[0x20];
    u8 f20;} Info;

static inline void link_set(Link *l, ds_ptr owner_va) {
    Link *cur;
    ds_ptr *new_head;
    ds_ptr p;

    new_head = NULL; // FAKE: seed from owner (NULL when owner is NULL) so the test reuses b
    if (owner_va != 0u) {
        new_head = &DS_PTR(Owner, owner_va)->head;
    }
    p = l->head;
    if (p != 0u) {
        cur = DS_PTR(Link, *DS_PTR(ds_ptr, p));
        if (cur != l) {
            do {
                p   = ds_host_to_va(&cur->next);
                cur = DS_PTR(Link, cur->next);
            } while (cur != l);
        }
        *DS_PTR(ds_ptr, p) = l->next;
    }
    if (new_head != NULL) {
        l->head   = ds_host_to_va(new_head);
        l->next   = *new_head;
        *new_head = ds_host_to_va(l);
    } else {
        l->head = 0;
        l->next = 0;
    }
}

static inline s16 ang_diff(const Ang *a, Ang b) {
    return (s16) (u16) (a->v - b.v);
}

static inline void ang_init(Ang *a, u16 v) {
    a->v = v;
}

static inline void ang_add_to(Ang *out, const Ang *a, Ang b) {
    out->v = a->v + b.v;
}

static inline void ent_calc_turn(Ent *e, Ang *out) {
    out->v = (s16) e->heading.v + (s16) (u16) (e->target.v - e->heading.v) / 2;
}

static inline void ang_set(Ang *dst, Ang src) {
    dst->v = src.v;
}

static inline void ent_turn_to(Ent *e, Ang from, Ang to) {
    if (from.v != to.v) {
        e->heading = to;
        e->fD0     = 1;
    }
}

static inline void ang_eq3(Ang *dst, Ang b) {
    Ang r;
    Ang s;
    r.v = dst->v + b.v;
    s = r;
    dst->v = s.v;
}

void func_02045990(ds_ptr self_va) {
    Obj *self = (self_va != 0u) ? DS_PTR(Obj, self_va) : NULL;
    ds_ptr mark;
    ds_ptr a_va, b_va, c_va;
    ds_ptr heading_va, ta_va, delta_va, tcb_va, tb_va;
    ds_ptr *a;
    ds_ptr *b;
    Ent *e4;
    Ang *heading;
    Ang *ta;
    Ang *delta;
    Ang *tcb;
    Ang back;
    Ang half;
    Ang n1;
    Ang *tb;
    Ang n2;
    Info *info;
    u8 kind;
    s32 d;
    Ent *e;

    mark = ds_stack_mark();
    a_va = ds_stack_alloc(sizeof(ds_ptr));
    a = DS_PTR(ds_ptr, a_va);
    b_va = ds_stack_alloc(sizeof(ds_ptr));
    b = DS_PTR(ds_ptr, b_va);
    c_va = ds_stack_alloc(sizeof(s32));
    heading_va = ds_stack_alloc(sizeof(Ang));
    heading = DS_PTR(Ang, heading_va);
    ta_va = ds_stack_alloc(sizeof(Ang));
    ta = DS_PTR(Ang, ta_va);
    delta_va = ds_stack_alloc(sizeof(Ang));
    delta = DS_PTR(Ang, delta_va);
    tcb_va = ds_stack_alloc(sizeof(Ang));
    tcb = DS_PTR(Ang, tcb_va);
    tb_va = ds_stack_alloc(sizeof(Ang));
    tb = DS_PTR(Ang, tb_va);
    e4 = DS_PTR(Ent, self->f4);

    if (!(e4->f6C4 & 4) && (e4->f6C4 & 2)) {
        func_02004b78(self->f4, 0x1D);
        self->fC |= 1;
        ds_stack_restore(mark);
        return;
    }
    *heading = e4->heading;
    if (func_0204a880(ds_host_to_va(e4->f5CE))) {
        if (func_0204a590(ds_host_to_va(e4->f5CE), heading_va)) {
            func_0204a5bc(delta_va, ds_host_to_va(e4->f5CE));
            ang_eq3(heading, *delta);
        }
    } else if (func_0202cb44(ds_host_to_va(e4->f5E0))) {
        func_0201811c(tcb_va, self->f4, (ds_ptr) func_0202cb44(ds_host_to_va(e4->f5E0)), 0);
        ang_set(heading, *tcb);
    }
    info = NULL;
    if (e4->f6EC != 0xFA) {
        ds_ptr info_va = func_0208dad8(e4->f6EC);
        info = (info_va != 0u) ? DS_PTR(Info, info_va) : NULL;
    }
    kind = 0;
    if (info != NULL) {
        kind = info->f20;
    }
    func_02007914(self->f4, heading->v, kind, 6, a_va, b_va, c_va);
    if (e4->f6C3 != 0x23 && *a != 0u) {
        func_0201811c(ta_va, self->f4, *a, 0);
        d = ang_diff(ta, DS_PTR(Ent, *a)->heading);
        if (d < 0) {
            d = -d;
        }
        if (d > 0x6000) {
            ang_init(&half, 0x8000);
            ang_add_to(&back, &DS_PTR(Ent, *a)->heading, half);
            ang_set(&e4->target, back);
            e = e4;
            ent_calc_turn(e, &n1);
            ent_turn_to(e, e->heading, n1);
            func_02004b78(self->f4, 0x11);
            self->fC |= 1;
            ds_stack_restore(mark);
            return;
        }
    }
    if (*b != 0u) {
        link_set(&self->link, *b);
        func_0201811c(tb_va, self->f4, *b, 0);
        ang_set(&e4->target, *tb);
    } else {
        ang_set(&e4->target, *heading);
    }
    e = e4;
    ent_calc_turn(e, &n2);
    ent_turn_to(e, e->heading, n2);
    e4->f1A8 |= 0x100;
    ds_stack_restore(mark);
}
