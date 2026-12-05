/* Converted from lsw2-cpp (func_020465ec) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct Angle {
    u16 v;} Angle;

struct Entity;

typedef struct Entity {
    ds_ptr vtable;
    u8 pad04[0x3c];
    u8 busy;
    u8 pad41[0x23];
    s32 timer;
    u8 pad68[0x62];
    Angle yaw;
    u8 padcc[0x82];
    u16 flag14e_0 : 1;
    u16 ready : 1;
    u16 flag14e_2 : 14;
    u8 pad150[0x32];
    u16 anim;
    u8 pad184[0x44a];
    u8 sub5ce[0xe6];
    Angle turn;} Entity;

typedef struct Trigger {
    ds_ptr vtable;
    ds_ptr entity;
    u8 pad08[4];
    u8 flags;
    u8 state;
    u8 pad0e[2];
    s32 delay;
    u8 pad14[2];
    u8 mode;
    u8 pad17[4];
    u8 done;} Trigger;

static inline Angle ang_make(u16 x) {
    Angle r;
    r.v = x;
    return r;
}
static inline Angle ang_add(const Angle *self, Angle o) {
    return ang_make(self->v + o.v);
}
static inline void ang_set(Angle *dst, Angle v) {
    dst->v = v.v;
}
static inline Angle ang_add_imm(const Angle *a, u16 v, Angle *k, Angle *r) {
    Angle b;
    r->v        = a->v + v;
    // FAKE: dead stack store of the added constant; target keeps strh #0x8000 to [sp,#0x10]
    *(u16 *) k  = v;
    // FAKE: dead by-value temp store; target keeps strh #0x8000 to [sp,#6]
    *(u16 *) &b = v;
    return *r;
}
static inline s32 ang_sub(const Angle *a, Angle b) {
    return (s16) (u16) (a->v - b.v);
}
static inline s32 ang_absdiff(const Angle *a, const Angle *b) {
    s32 d = ang_sub(a, *b);
    if (d < 0) {
        d = -d;
    }
    return d;
}
static inline void ent_turn(ds_ptr e_va, const Angle *a, Angle *k, Angle *r) {
    ang_set(&DS_PTR(Entity, e_va)->turn, ang_add_imm(a, 0x8000, k, r));
}

void func_020465ec(ds_ptr self_va) {
    Trigger *self = DS_PTR(Trigger, self_va);
    ds_ptr ent_va = self->entity;
    Entity *ent = DS_PTR(Entity, ent_va);
    u8 busy     = ent->busy;
    ds_ptr mark;
    ds_ptr a_va;
    ds_ptr b_va;
    ds_ptr frames_va;
    ds_ptr limit_va;
    Angle *a;
    Angle *b;
    s32 *frames;
    s32 *limit;
    ds_ptr fn_va;
    u8 v;

    mark      = ds_stack_mark();
    a_va      = ds_stack_alloc((u32) sizeof(Angle));
    b_va      = ds_stack_alloc((u32) sizeof(Angle));
    frames_va = ds_stack_alloc((u32) sizeof(s32));
    limit_va  = ds_stack_alloc((u32) sizeof(s32));
    a         = DS_PTR(Angle, a_va);
    b         = DS_PTR(Angle, b_va);
    frames    = DS_PTR(s32, frames_va);
    limit     = DS_PTR(s32, limit_va);

    switch (self->state) {
        case 0: {
            Entity *e = ent;
            Angle r;
            Angle k;

            self->mode = (u8) func_0208e190(ent_va);
            if (self->mode == 2 && func_0204a590(ent_va + 0x5ceu, a_va) != 0) {
                func_0204a5bc(b_va, ent_va + 0x5ceu);
                ang_set(a, ang_add(a, *b));
                if (ang_absdiff(a, &e->yaw) > 0x5555) {
                    ent_turn(ent_va, a, &k, &r);
                    self->mode = 8;
                }
            }

            v = DS_FIELD_R(u8, DS_ADDR(data_020ed2e9), (u32) self->mode * 16u);
            DS_VCALL(ent_va, 0x24u, void (*)(ds_ptr, u8, s32, s32, s32),
                     ent_va, v, 0, 1, 0);
            func_02006b24(ent_va);
            func_02007f24(frames_va, 1.55);
            ent->timer = *frames;
            fn_va = DS_FIELD_R(ds_ptr, DS_ADDR(data_020ed2ec),
                               (u32) self->mode * 16u);
            if (fn_va != 0u) {
                DS_ICALL(fn_va, void (*)(ds_ptr, s32), self_va, 1);
            }
            self->state = 1;
            if (ent->timer != 0) {
                ent->busy = 0;
            }
            self->delay = 4;
            break;
        }
        case 1:
            if (busy != 0) {
                self->state = 5;
                DS_VCALL(self_va, 0x0cu, void (*)(ds_ptr), self_va);
            } else {
                if (ent->timer <= 0) {
                    self->state = 5;
                }
                func_02046bb8(self_va, 1);
                func_020469d0(self_va);
            }
            break;
        case 5:
            func_02046bb8(self_va, 1);
            func_02007f24(limit_va, -2.2);
            if (ent->timer <= *limit) {
                self->done = 1;
            }
            if (self->done != 0) {
                if (ent->ready == 1) {
                    v = DS_FIELD_R(u8, DS_ADDR(data_020ed2eb),
                                   (u32) self->mode * 16u);
                    if (v != 0xf5u && v != ent->anim) {
                        DS_VCALL(ent_va, 0x24u,
                                 void (*)(ds_ptr, u8, s32, s32, s32),
                                 ent_va, v, 1, 1, 0);
                    }
                }
            } else {
                if (ent->ready == 1) {
                    v = DS_FIELD_R(u8, DS_ADDR(data_020ed2ea),
                                   (u32) self->mode * 16u);
                    if (v != 0xf5u && v != ent->anim) {
                        DS_VCALL(ent_va, 0x24u,
                                 void (*)(ds_ptr, u8, s32, s32, s32),
                                 ent_va, v, 0, 1, 0);
                    }
                }
            }
            if (ent->busy != 0) {
                v = DS_FIELD_R(u8, DS_ADDR(data_020ed2f5),
                               (u32) self->mode * 16u);
                if (v != 0x1fu) {
                    func_02046d00(self_va, v);
                } else {
                    self->flags |= 1;
                }
                self->state = 6;
            }
            func_020469d0(self_va);
            break;
        case 6:
            func_02046bb8(self_va, 1);
            if (func_02046990(self_va) != 0) {
                self->flags |= 1;
            } else {
                func_020469d0(self_va);
            }
            break;
    }
    if (DS_FIELD_R(u8, DS_ADDR(data_020ed2f0), (u32) self->mode * 16u) != 0 &&
        !(self->flags & 1)) {
        DS_VCALL(ent_va, 0x38u, void (*)(ds_ptr), ent_va);
    }
    ds_stack_restore(mark);
}
