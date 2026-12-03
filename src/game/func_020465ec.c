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

typedef void (*ModeFn)(ds_ptr , int);

typedef struct ModeFnRow {
    ModeFn fn;
    u8 pad04[12];} ModeFnRow;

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
static inline void ent_turn(ds_ptr e, const Angle *a, Angle *k, Angle *r) {
    ang_set(&e->turn, ang_add_imm(a, 0x8000, k, r));
}

void func_020465ec(ds_ptr self) {
    ds_ptr ent = self->entity;
    u8 busy     = ent->busy;
    s32 frames;
    s32 limit;
    ModeFn fn;
    u8 v;

    switch (self->state) {
        case 0: {
            ds_ptr e;
            Angle a;
            Angle b;
            Angle r;
            Angle k;

            self->mode = func_0208e190(ent);
            if (self->mode == 2 && func_0204a590(self->entity->sub5ce, &a)) {
                func_0204a5bc(&b, self->entity->sub5ce);
                ang_set(&a, ang_add(&a, b));
                e = self->entity;
                if (ang_absdiff(&a, &e->yaw) > 0x5555) {
                    ent_turn(e, &a, &k, &r);
                    self->mode = 8;
                }
            }

            self->entity->action(DS_ADDR(data_020ed2e9)[self->mode * 16], 0, 1, 0);
            func_02006b24(self->entity);
            func_02007f24(&frames, 1.55);
            self->entity->timer = frames;
            fn                  = DS_ADDR(data_020ed2ec)[self->mode].fn;
            if (fn != 0) {
                fn(self, 1);
            }
            self->state = 1;
            if (self->entity->timer != 0) {
                self->entity->busy = 0;
            }
            self->delay = 4;
            break;
        }
        case 1:
            if (busy != 0) {
                self->state = 5;
                DS_VCALL(self, 0x0cu, void (*)(ds_ptr), self);
            } else {
                if (ent->timer <= 0) {
                    self->state = 5;
                }
                func_02046bb8(self, 1);
                func_020469d0(self);
            }
            break;
        case 5:
            func_02046bb8(self, 1);
            func_02007f24(&limit, -2.2);
            if (self->entity->timer <= limit) {
                self->done = 1;
            }
            if (self->done != 0) {
                if (self->entity->ready == 1) {
                    v = DS_ADDR(data_020ed2eb)[self->mode * 16];
                    if (v != 0xf5 && v != self->entity->anim) {
                        self->entity->action(v, 1, 1, 0);
                    }
                }
            } else {
                if (self->entity->ready == 1) {
                    v = DS_ADDR(data_020ed2ea)[self->mode * 16];
                    if (v != 0xf5 && v != self->entity->anim) {
                        self->entity->action(v, 0, 1, 0);
                    }
                }
            }
            if (self->entity->busy != 0) {
                v = DS_ADDR(data_020ed2f5)[self->mode * 16];
                if (v != 0x1f) {
                    func_02046d00(self, v);
                } else {
                    self->flags |= 1;
                }
                self->state = 6;
            }
            func_020469d0(self);
            break;
        case 6:
            func_02046bb8(self, 1);
            if (func_02046990(self)) {
                self->flags |= 1;
            } else {
                func_020469d0(self);
            }
            break;
    }
    if (DS_ADDR(data_020ed2f0)[self->mode * 16] != 0 && !(self->flags & 1)) {
        self->entity->unknown38();
    }
}
