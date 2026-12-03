/*
 * Pure native C11 implementation of func_0203c17c (0x0203c17c, 15,548 B).
 *
 * Audited against ../lsw2-cpp/build/usa/asm/_dsd_gap@main_158.s and
 * func-0203c17c-20261117a-cpp/scratch/func_0203c17c.cpp:
 *   - All 8 direct callees (`FX_Div`, `func_02004b78`, `func_02007eb4`,
 *     `func_02018210`, `func_0204a5f8`, `func_0204a62c`, `func_02062b3c`,
 *     `func_020985d8`) and both global symbols (`data_0210930c`, `data_027e0308`)
 *     verified 1:1.
 *   - All 3 virtual call slots (`0x24` action, `0x2c` interact, `0x44` unknown44)
 *     lowered to `DS_VCALL`.
 *   - Outer switch covers states `0..6` (with state `4` sharing case `0`);
 *     all struct byte offsets statically verified via `DS_STATIC_ASSERT`.
 */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct Rot {
    u16 x;
    u16 y;
    u16 z;
    u16 w;
} Rot;

typedef struct Vec {
    s32 x;
    s32 y;
    s32 z;
} Vec;

typedef struct Pad {
    u16 cur;
    u16 prev;
    u16 pressed;
    u16 released;
} Pad;

typedef struct Anchor {
    u8  pad0[4];
    Vec pos;    /* +0x04 */
    u8  pad10[0x18];
    Rot rot;    /* +0x28 */
} Anchor;

typedef struct Entity {
    ds_ptr vtable;     /* +0x000 */
    u8     pad4[4];
    u32    flags;      /* +0x008 */
    u16    kind;       /* +0x00c */
    u8     padE[0x22];
    ds_ptr anchor;     /* +0x030 */
    u8     pad34[0x2c];
    Vec    vel;        /* +0x060 */
    u8     pad6c[0x44];
    Vec    pos;        /* +0x0b0 */
    u8     padbc[0xc];
    Rot    rot;        /* +0x0c8 */
    u8     rotDirty;   /* +0x0d0 */
    u8     posDirty;   /* +0x0d1 */
    u8     padd2[0x76];
    ds_ptr heightp;    /* +0x148 */
    u8     pad14c[2];
    u16    bits;       /* +0x14e (bit 1 == b1) */
    u8     pad150[0x44];
    u32    f194;       /* +0x194 */
    u8     pad198[0x7a];
    u16    type;       /* +0x212 */
    u8     pad214[0x3ba];
    Pad    pad;        /* +0x5ce */
    u8     held;       /* +0x5d6 */
    u8     pad5d7[0xd5];
    ds_ptr grab;       /* +0x6ac */
    u8     pad6b0[4];
    u16    yaw;        /* +0x6b4 */
    u8     pad6b6[8];
    u8     hit;        /* +0x6be */
} Entity;

typedef struct Ctrl {
    s32    state;      /* +0x00 */
    ds_ptr target;     /* +0x04 */
    ds_ptr self;       /* +0x08 */
    u8     padC[4];
    s32    timer;      /* +0x10 */
    ds_ptr carried;    /* +0x14 */
    u8     seek;       /* +0x18 */
} Ctrl;

typedef struct Owner {
    u8     pad0[0x10];
    ds_ptr ctrl;       /* +0x10 */
} Owner;

typedef struct Node {
    ds_ptr obj;        /* +0x00 */
    ds_ptr next;       /* +0x04 */
} Node;

typedef struct List {
    u8     pad0[4];
    ds_ptr head;       /* +0x04 */
} List;

typedef struct Game {
    u8     pad0[0x4c];
    ds_ptr player;     /* +0x4c */
} Game;

DS_STATIC_ASSERT(offsetof(Anchor, pos) == 0x04, "Anchor.pos");
DS_STATIC_ASSERT(offsetof(Anchor, rot) == 0x28, "Anchor.rot");
DS_STATIC_ASSERT(offsetof(Entity, flags) == 0x008, "Entity.flags");
DS_STATIC_ASSERT(offsetof(Entity, kind) == 0x00c, "Entity.kind");
DS_STATIC_ASSERT(offsetof(Entity, anchor) == 0x030, "Entity.anchor");
DS_STATIC_ASSERT(offsetof(Entity, vel) == 0x060, "Entity.vel");
DS_STATIC_ASSERT(offsetof(Entity, pos) == 0x0b0, "Entity.pos");
DS_STATIC_ASSERT(offsetof(Entity, rot) == 0x0c8, "Entity.rot");
DS_STATIC_ASSERT(offsetof(Entity, rotDirty) == 0x0d0, "Entity.rotDirty");
DS_STATIC_ASSERT(offsetof(Entity, posDirty) == 0x0d1, "Entity.posDirty");
DS_STATIC_ASSERT(offsetof(Entity, heightp) == 0x148, "Entity.heightp");
DS_STATIC_ASSERT(offsetof(Entity, bits) == 0x14e, "Entity.bits");
DS_STATIC_ASSERT(offsetof(Entity, f194) == 0x194, "Entity.f194");
DS_STATIC_ASSERT(offsetof(Entity, type) == 0x212, "Entity.type");
DS_STATIC_ASSERT(offsetof(Entity, pad) == 0x5ce, "Entity.pad");
DS_STATIC_ASSERT(offsetof(Entity, held) == 0x5d6, "Entity.held");
DS_STATIC_ASSERT(offsetof(Entity, grab) == 0x6ac, "Entity.grab");
DS_STATIC_ASSERT(offsetof(Entity, yaw) == 0x6b4, "Entity.yaw");
DS_STATIC_ASSERT(offsetof(Entity, hit) == 0x6be, "Entity.hit");

enum State {
    STATE_0 = 0,
    STATE_1 = 1,
    STATE_2 = 2,
    STATE_3 = 3,
    STATE_4 = 4,
    STATE_5 = 5,
    STATE_6 = 6,
    STATE_7 = 7
};

static inline s32 fx_mul(s32 a, s32 b) {
    return (s32)(((s64)a * b + 0x800) >> 12);
}

static inline void ent_action(ds_ptr ent_va, s32 a0, s32 a1, s32 a2, s32 a3) {
    DS_VCALL(ent_va, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), ent_va, a0, a1, a2, a3);
}

static inline void ent_interact(ds_ptr ent_va, ds_ptr other_va, s32 a1, s32 a2) {
    DS_VCALL(ent_va, 0x2cu, void (*)(ds_ptr, ds_ptr, s32, s32), ent_va, other_va, a1, a2);
}

static inline s32 ent_unknown44(ds_ptr ent_va) {
    return DS_VCALL(ent_va, 0x44u, s32 (*)(ds_ptr), ent_va);
}

static inline s32 ent_height(const Entity *e) {
    if (e->heightp != 0u) {
        return DS_FIELD_R(s32, e->heightp, 0);
    }
    return 0;
}

static inline void ent_set_pos(Entity *e, Vec p) {
    if (e->pos.x != p.x || e->pos.y != p.y || e->pos.z != p.z) {
        e->pos      = p;
        e->posDirty = 1;
    }
}

static inline void ent_set_rot(Entity *e, Rot r) {
    if (!(r.x == e->rot.x && r.y == e->rot.y && r.z == e->rot.z)) {
        e->rot.x    = r.x;
        e->rot.y    = r.y;
        e->rot.z    = r.z;
        e->rotDirty = 1;
    }
}

static inline s32 dist_entities(ds_ptr a_va, ds_ptr b_va) {
    ds_ptr mark   = ds_stack_mark();
    ds_ptr out_va = ds_stack_alloc(4u);
    func_02007eb4(out_va, a_va + (u32)offsetof(Entity, pos), b_va + (u32)offsetof(Entity, pos));
    s32 d = DS_FIELD_R(s32, out_va, 0);
    ds_stack_restore(mark);
    return d;
}

static inline u16 yaw_of(s32 x, s32 z) {
    return (u16)func_020985d8(x, z);
}

static inline void drop_carried(Ctrl *c) {
    if (c->carried != 0u) {
        Entity *carried = DS_PTR(Entity, c->carried);
        carried->flags |= 2u;
    }
    c->carried = 0u;
}

static inline void release_target(Ctrl *c) {
    if (c->target != 0u) {
        Entity *t = DS_PTR(Entity, c->target);
        t->held   = 0;
        t->flags |= 0x20u;
    }
    c->target = 0u;
}

static inline void drop_target(Ctrl *c) {
    ds_ptr t_va = c->target;
    if (t_va != 0u) {
        Entity *t = DS_PTR(Entity, t_va);
        Rot     r = t->rot;
        r.x       = 0;
        r.z       = 0;
        ent_set_rot(t, r);
        if (c->target != 0u) {
            Entity *t2 = DS_PTR(Entity, c->target);
            t2->held   = 0;
            t2->flags |= 0x20u;
        }
        c->target = 0u;
    }
}

static inline void set_state(Ctrl *c, s32 next) {
    if (c->state == next) {
        return;
    }
    switch (next) {
    case STATE_0:
        ent_action(c->self, 0xe2, 1, 1, 0);
        break;
    case STATE_2:
        ent_action(c->self, 0x21, 1, 1, 0);
        break;
    case STATE_3:
        ent_action(c->self, 0xe1, 1, 1, 0);
        break;
    case STATE_4:
        c->timer = 0;
        ent_action(c->self, 0x34, 1, 1, 0);
        break;
    case STATE_6: {
        drop_carried(c);
        drop_target(c);
        ds_ptr  o_va = c->self;
        Entity *o    = DS_PTR(Entity, o_va);
        o->hit       = 0;
        ent_interact(o_va, o_va, ent_unknown44(o_va), 0);
        c->seek = 1;
        if (DS_PTR(Entity, c->self)->flags & 0x802u) {
            next = STATE_7;
        } else {
            ent_action(c->self, 0xe0, 0, 1, 0);
        }
        break;
    }
    case STATE_5:
        ent_action(c->self, 0xe3, 1, 1, 0);
        break;
    case STATE_7:
        break;
    default:
        break;
    }
    c->state = next;
}

static inline bool try_grab(Ctrl *c) {
    if (c->carried == 0u) {
        Entity *self = DS_PTR(Entity, c->self);
        ds_ptr  p_va = self->grab;
        if (p_va != 0u) {
            Entity *p = DS_PTR(Entity, p_va);
            if (p->kind == 4u && p->type == 0x129u) {
                if (dist_entities(c->self, p_va) < 0x28000) {
                    c->carried = p_va;
                    self->grab = 0u;
                    set_state(c, STATE_5);
                    Entity *car = DS_PTR(Entity, c->carried);
                    car->f194 &= 0xfebff8ffu;
                    return true;
                }
            }
        }
    }
    return false;
}

static inline void face_target(Ctrl *c) {
    Entity *t = DS_PTR(Entity, c->target);
    Entity *s = DS_PTR(Entity, c->self);
    s32     dx = t->pos.x - s->pos.x;
    s32     dz = t->pos.z - s->pos.z;
    u16     yaw = yaw_of(dx, dz);
    func_02018210(c->self, yaw, 0x71cu);
    s->yaw = s->rot.y;
}

static inline ds_ptr find_nearest_target(Ctrl *c, s32 *out_best) {
    ds_ptr who_va = 0u;
    s32    best   = 0x7fffffff;
    if (c->seek != 0u) {
        who_va = DS_PTR(Game, DS_ADDR(data_0210930c))->player;
        best   = dist_entities(c->self, who_va);
    }
    ds_ptr n_va = DS_PTR(List, DS_ADDR(data_027e0308))->head;
    while (n_va != 0u) {
        Node  *n    = DS_PTR(Node, n_va);
        ds_ptr e_va = n->obj;
        n_va        = n->next;
        Entity *e   = DS_PTR(Entity, e_va);
        if (e_va != c->self && (e->flags & 0x803u) == 1u) {
            s32 d = dist_entities(c->self, e_va);
            if ((d < best && c->seek == 0u) || d < 0x14000) {
                best   = d;
                who_va = e_va;
            }
        }
    }
    *out_best = best;
    return who_va;
}

void func_0203c17c(ds_ptr arg0_va) {
    Owner *arg0 = DS_PTR(Owner, arg0_va);
    Ctrl  *c    = DS_PTR(Ctrl, arg0->ctrl);

    switch (c->state) {
    case STATE_1: {
        if (try_grab(c)) {
            break;
        }
        Entity *obj = DS_PTR(Entity, c->self);
        if (obj->hit != 0u) {
            set_state(c, STATE_6);
            break;
        }
        s32    best;
        ds_ptr who_va = find_nearest_target(c, &best);
        if (best < 0x14000) {
            c->target = who_va;
            if (func_02062b3c(0x32u) != 0) {
                set_state(c, STATE_2);
            } else {
                set_state(c, STATE_3);
            }
            break;
        }
        s32 go = 0;
        if (best > 0x64000 && c->state != STATE_4 && c->timer++ > 0x46) {
            go = 1;
        }
        if (go != 0) {
            c->target = who_va;
            if (who_va != 0u) {
                c->timer = 0;
                func_02004b78(c->target, 0x1f);
            }
            set_state(c, STATE_0);
            break;
        }
        if (who_va != 0u) {
            Entity *who    = DS_PTR(Entity, who_va);
            u16     dir    = yaw_of(who->pos.x - obj->pos.x, who->pos.z - obj->pos.z);
            ds_ptr  mark   = ds_stack_mark();
            ds_ptr  dir_va = ds_stack_alloc(4u);
            DS_FIELD_W(u16, dir_va, 0, dir);
            func_0204a5f8(c->self + (u32)offsetof(Entity, pad), dir_va);
            ds_stack_restore(mark);
            Pad *pd      = &DS_PTR(Entity, c->self)->pad;
            pd->cur     |= 0x40u;
            u16 changed  = (u16)(pd->cur ^ pd->prev);
            pd->pressed  = (u16)(pd->cur & changed);
            pd->released = (u16)(pd->prev & changed);
        }
        break;
    }

    case STATE_5: {
        Entity *obj = DS_PTR(Entity, c->self);
        if (obj->hit != 0u) {
            set_state(c, STATE_6);
            break;
        }
        if (c->carried != 0u) {
            ds_ptr t_va = obj->anchor;
            if (t_va != 0u) {
                Anchor *t = DS_PTR(Anchor, t_va);
                Entity *h = DS_PTR(Entity, c->carried);
                if (ent_height(obj) < 0x14000) {
                    Vec v;
                    v.x = FX_Div(fx_mul(h->pos.x, 0x7000) + t->pos.x, 0x8000);
                    v.y = FX_Div(fx_mul(h->pos.y, 0x7000) + t->pos.y, 0x8000);
                    v.z = FX_Div(fx_mul(h->pos.z, 0x7000) + t->pos.z, 0x8000);
                    ent_set_pos(h, v);
                    Rot r;
                    r.z = (u16)FX_Div((s32)(u16)(t->rot.z - h->rot.z), 0x8000);
                    r.y = (u16)FX_Div((s32)(u16)(t->rot.y - h->rot.y), 0x8000);
                    r.x = (u16)FX_Div((s32)(u16)(t->rot.x - h->rot.x), 0x8000);
                    r.w = 0;
                    ent_set_rot(h, r);
                } else {
                    ent_set_pos(h, t->pos);
                    ent_set_rot(h, t->rot);
                }
            }
            if (ent_height(DS_PTR(Entity, c->self)) > 0xb3000) {
                drop_carried(c);
            }
        }
        if (((DS_PTR(Entity, c->self)->bits >> 1) & 1u) == 1u) {
            drop_carried(c);
            set_state(c, STATE_1);
        }
        break;
    }

    case STATE_0:
    case STATE_4: {
        if (try_grab(c)) {
            break;
        }
        if (c->target != 0u) {
            face_target(c);
        }
        Entity *self = DS_PTR(Entity, c->self);
        if (self->hit != 0u) {
            c->target = 0u;
            set_state(c, STATE_6);
        } else if (((self->bits >> 1) & 1u) == 1u) {
            c->target = 0u;
            set_state(c, STATE_1);
        }
        break;
    }

    case STATE_2: {
        if (try_grab(c)) {
            break;
        }
        Entity *self = DS_PTR(Entity, c->self);
        if (self->hit != 0u) {
            set_state(c, STATE_6);
            break;
        }
        face_target(c);
        if (((self->bits >> 1) & 1u) == 1u) {
            set_state(c, STATE_1);
        }
        break;
    }

    case STATE_3: {
        Entity *self = DS_PTR(Entity, c->self);
        if (self->hit != 0u) {
            set_state(c, STATE_6);
            break;
        }
        if (c->target != 0u) {
            s32 h1 = ent_height(self);
            if (h1 > 0x6a000 && ent_height(self) <= 0x6c000) {
                ent_interact(c->target, c->self, ent_unknown44(c->self), 0);
            }
            if (ent_height(self) < 0x1d000) {
                s32    best;
                ds_ptr who_va = find_nearest_target(c, &best);
                if (best < 0x1a000) {
                    c->target = who_va;
                } else {
                    if (c->target != 0u) {
                        DS_PTR(Entity, c->target)->held = 0;
                    }
                    c->target = 0u;
                    set_state(c, STATE_1);
                    break;
                }
                face_target(c);
            } else if (ent_height(self) < 0x7d000 &&
                       (DS_PTR(Entity, c->target)->flags & 0x802u) == 0u) {
                Entity *tgt = DS_PTR(Entity, c->target);
                tgt->held   = 1;
                tgt->flags &= ~0x20u;
                ds_ptr t_va = self->anchor;
                if (t_va != 0u) {
                    Anchor *t  = DS_PTR(Anchor, t_va);
                    tgt->vel.x = t->pos.x - tgt->pos.x;
                    tgt->vel.y = t->pos.y - tgt->pos.y;
                    tgt->vel.z = t->pos.z - tgt->pos.z;
                    ent_set_rot(tgt, t->rot);
                }
            } else {
                drop_target(c);
            }
        }
        try_grab(c);
        if (((DS_PTR(Entity, c->self)->bits >> 1) & 1u) == 1u || c->carried != 0u) {
            release_target(c);
            if (c->carried == 0u) {
                set_state(c, STATE_1);
            }
        }
        break;
    }

    case STATE_6: {
        if (((DS_PTR(Entity, c->self)->bits >> 1) & 1u) == 1u) {
            s32    best;
            ds_ptr who_va = find_nearest_target(c, &best);
            c->target     = who_va;
            if (who_va != 0u) {
                func_02004b78(who_va, 0x1f);
            }
            set_state(c, STATE_0);
        }
        break;
    }

    default:
        break;
    }

    func_0204a62c(c->self + (u32)offsetof(Entity, pad), c->self);
}
