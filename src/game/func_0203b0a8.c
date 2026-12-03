/* Converted from lsw2-cpp (func_0203b0a8) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

// Fixed-point 20.12 and allocation / state constants observed in this routine.
enum {
    FX_ONE           = 0x1000,
    ACTOR_SIZE       = 0x1c0,
    ACTOR_HEAP       = 3,
    ACTOR_ALIGN      = 4,
    ACTOR_TYPE_FLAGS = 8,
    ACTOR_MODEL_IDX  = 6,
    ACTOR_SCALE      = 1,
    FLAG_BIT24       = 0x1000000,
    ACTION_ID_19     = 0x19,
    ACTION_ID_0      = 0,
    INTERACT_ARG     = 4,
    TIMER_INIT       = 30,
    STATE_INIT       = 0,
    STATE_ACTIVE     = 1,
    STATE_WAIT       = 2,
    STATE_IDLE       = 3,
    STATE_CLEANUP    = 4
};

typedef struct V3 {
    s32 x, y, z;} V3;

typedef struct R3 {
    u16 x, y, z;} R3;

// 0x48-byte transform record populated by func_020accac (pos at +0x24,
// scale at +0x30, rotation at +0x3c, dirty flags at +0x44..+0x45).
typedef struct Mtx {
    s32 d[0x12];} Mtx;

typedef struct Flags14E {
    u16 b0 : 1;
    u16 b1 : 1;
    u16 rest : 14;} Flags14E;

// Declaration-only partial interfaces: unknown virtuals retain observed vtable slots.
/* Lowered decl-only C++ vtable class Target to DS_VCALL */

typedef struct Entity {
    ds_ptr vtable;
    u8 pad04[0x40 - 0x04];
    u8 field_40;
    u8 pad41[0x64 - 0x41];
    s32 field_64;
    u8 pad68[0xb0 - 0x68];
    V3 pos;
    u8 padbc[0xca - 0xbc];
    u16 field_ca;
    u8 padcc[0x14e - 0xcc];
    Flags14E field_14e;
    u8 pad150[0x194 - 0x150];
    s32 field_194;
    u8 pad198[0x1ad - 0x198];
    u8 field_1ad;
    u8 pad1ae[0x6ba - 0x1ae];
    u8 field_6ba;
    u8 field_6bb;} Entity;

// Spawned 0x1c0-byte actor constructed by func_0200af90.
typedef struct Actor {
    u8 pad00[0xb0];
    V3 pos;                // +0xb0
    u8 padbc[0xd1 - 0xbc];
    u8 dirty;              // +0xd1: set when pos changes} Actor;

// State-controller object dispatched from vtable data_020fe168.
typedef struct Self {
    ds_ptr vtbl; // +0x00
    ds_ptr entity;        // +0x04
    u8 pad08[0x0c - 0x08];
    u8 field_c;            // +0x0c: bit 0 set on completion / abort
    u8 field_d;            // +0x0d: state index (0..4)
    u8 pad0e[0x10 - 0x0e];
    ds_ptr target;        // +0x10
    s32 timer;             // +0x14: countdown in STATE_ACTIVE (starts at 30)
    u8 pad18[0x20 - 0x18];
    s32 start_y;           // +0x20: entity->pos.y captured on STATE_INIT
    u8 pad24[0x30 - 0x24];
    ds_ptr actor; // +0x30: spawned actor synced to entity->pos in STATE_ACTIVE} Self;

typedef struct Data020EF590Entry {
    s32 x;
    u8 pad[0x14];} Data020EF590Entry;

static inline s32 fx_from_double(f64 value) {
    s32 r;
    func_02007f24(&r, value);
    return r;
}

static inline s32 v3_ne(const V3 *a, const V3 *b) {
    s32 r;
    if (a->x != b->x || a->y != b->y || a->z != b->z) {
        r = 1;
    } else {
        r = 0;
    }
    return r;
}

static inline void v3_set(V3 *d, const V3 *s) {
    if (d != s) {
        d->x = s->x;
        d->y = s->y;
        d->z = s->z;
    }
}

static inline void actor_set_pos(Actor *a, const V3 *v) {
    if (v3_ne(&a->pos, v)) {
        v3_set(&a->pos, v);
        a->dirty = 1;
    }
}

static inline void v3_init(V3 *v, s32 x, s32 y, s32 z) {
    v->x = x;
    v->y = y;
    v->z = z;
}

static inline void r3_init_zero_y(R3 *r, ds_ptr e) {
    r->x = 0;
    r->y = e->field_ca;
    r->z = 0;
}

// Per-frame state update (dispatched via data_020fe168). First runs the shared
// abort check func_0203b4f0, then steps self->field_d through states 0..4:
// - STATE_INIT (0): requires entity->field_194 bit 24 and non-null target (else
//   sets self->field_c bit 0). Sets flags, triggers DS_VCALL(entity, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), entity, 0x19, 1, 1, 0),
//   allocates/constructs the 0x1c0-byte actor at entity pos/yaw with unit scale
//   via func_0205e80c/func_020accac/func_0200af90, faces/links entity to target
//   (func_02018200), initializes timer=30, start_y, field_64=0.4, field_40=0,
//   and advances to STATE_ACTIVE.
// - STATE_ACTIVE (1): decrements timer. On expiry, zeroes field_64/field_194,
//   switches to STATE_WAIT, calls func_0203b574(self, 0), DS_VCALL(entity, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), entity, 0x19,0,1,0),
//   and DS_VCALL(entity, 0x2cu, void (*)(ds_ptr, ds_ptr, s32, s32), entity, target, DS_VCALL(target, 0x44u, s32 (*)(ds_ptr), target), 4). While running, sets
//   field_64 to 0.115 once entity->pos.y - start_y >= 6.0 else 0.4, and toggles
//   func_0203b574 with (timer % 2 == 0). Syncs self->actor->pos to entity->pos.
// - STATE_WAIT (2): waits until entity->field_14e.b1 == 1, then calls
//   func_0203b574(self, 0), DS_VCALL(entity, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), entity, 0, 0, 1, 0), sets field_40=1, and
//   moves to STATE_CLEANUP.
// - STATE_CLEANUP (4): sets field_40=1, restores entity->field_194 from
//   DS_ADDR(data_020ef590)[entity->field_6bb].x, clears field_6ba/field_1ad, and marks
//   self->field_c bit 0.
void func_0203b0a8(ds_ptr self) {
    func_0203b4f0(self);
    switch (self->field_d) {
        case STATE_INIT:
            if ((self->entity->field_194 & FLAG_BIT24) != 0 && self->target != (void *) 0) {
                Actor *a;
                self->entity->field_1ad = 1;
                self->entity->field_6ba = 1;
                DS_VCALL(self->entity, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), self->entity, ACTION_ID_19, 1, 1, 0);
                {
                    s32 ok = 0; // FAKE: models mwcc C++ empty-dtor conditional-temp guard flag (~Mtx() {}) without emitting a
                                // weak COMDAT _ZN...D1Ev section
                    a = (Actor *) func_0205e80c(ACTOR_SIZE, ACTOR_HEAP, ACTOR_ALIGN);
                    if (a != (void *) 0) {
                        Mtx mtx;
                        V3 scale;
                        R3 rot;
                        v3_init(&scale, FX_ONE, FX_ONE, FX_ONE);
                        r3_init_zero_y(&rot, self->entity);
                        func_020accac(&mtx, &self->entity->pos, &rot, &scale);
                        ok = 1; // FAKE: guard set after Mtx ctor triggers local CSE with scale=1 before func_0200af90
                        a  = func_0200af90(a, ACTOR_TYPE_FLAGS, ACTOR_MODEL_IDX, ACTOR_SCALE, 0, &mtx);
                    }
                    if (ok) { // FAKE: folded away in backend after local CSE (models empty ~Mtx() {} conditional cleanup)
                        a = (Actor *) ((s32) a + 0);
                    }
                }
                self->actor = a;
                func_02018200(self->entity, self->target, 0);
                self->timer            = TIMER_INIT;
                self->field_d          = STATE_ACTIVE;
                self->start_y          = self->entity->pos.y;
                self->entity->field_64 = fx_from_double(0.4);
                self->entity->field_40 = 0;
            } else {
                self->field_c |= 1;
            }
            break;
        case STATE_ACTIVE:
            if (self->timer-- == 0) {
                s32 r;
                self->entity->field_64 = 0;
                self->field_d          = STATE_WAIT;
                func_0203b574(self, 0);
                DS_VCALL(self->entity, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), self->entity, ACTION_ID_19, 0, 1, 0);
                self->entity->field_194 = 0;
                r                       = DS_VCALL(self->target, 0x44u, s32 (*)(ds_ptr), self->target);
                DS_VCALL(self->entity, 0x2cu, void (*)(ds_ptr, ds_ptr, s32, s32), self->entity, self->target, r, INTERACT_ARG);
            } else {
                if (self->entity->pos.y - self->start_y >= fx_from_double(6.0)) {
                    self->entity->field_64 = fx_from_double(0.115);
                } else {
                    self->entity->field_64 = fx_from_double(0.4);
                }
                if ((self->timer % 2) == 0) {
                    func_0203b574(self, 1);
                } else {
                    func_0203b574(self, 0);
                }
            }
            actor_set_pos(self->actor, &self->entity->pos);
            break;
        case STATE_WAIT:
            if (self->entity->field_14e.b1 != 1) {
                return;
            }
            func_0203b574(self, 0);
            DS_VCALL(self->entity, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), self->entity, ACTION_ID_0, 0, 1, 0);
            self->field_d          = STATE_CLEANUP;
            self->entity->field_40 = 1;
            break;
        case STATE_IDLE:
            break;
        case STATE_CLEANUP:
            self->entity->field_40  = 1;
            self->entity->field_194 = DS_ADDR(data_020ef590)[self->entity->field_6bb].x;
            self->entity->field_6ba = 0;
            self->entity->field_1ad = 0;
            self->field_c |= 1;
            break;
    }
}
