/* Converted from lsw2-cpp (func_020922f4) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct {
    s32 x, y, z;} Vec3;

typedef struct {
    u16 v;} Ang;

typedef struct {
    Ang x, y, z, w;} Rot;

typedef struct Entity {
    u8 pad00[0xb0];
    Vec3 pos;
    u8 padbc[0xc8 - 0xbc];
    Rot rot;
    u8 rot_dirty;
    u8 padd1[0x69c - 0xd1];
    u8 f69c[4];
    Vec3 v6a0;
    u8 pad6ac[0x6b4 - 0x6ac];
    Ang f6b4;
    s16 f6b6;
    u8 pad6b8[3];
    u8 selector; /* entity_selector passed to func_02091b88 */
    u8 pad6bc[0x6e8 - 0x6bc];
    u16 items[(0x7fc - 0x6e8) / 2];
    s32 f7fc;
    u8 pad800[4];
    s32 f804;} Entity;

typedef struct Holder {
    u8 pad[0x4c];
    ds_ptr slots[4];
    u8 pad5c[0x92c - 0x5c];
    u8 active;} Holder;

typedef struct {
    u8 pad[0x29];
    u8 count;} Config;


static inline int ang_eq(const Ang *a, Ang b) {
    return a->v == b.v;
}
static inline void ang_set(Ang *d, u16 v) {
    Ang a;
    a.v = v;
    *d  = a;
}
static inline void vec_set(Vec3 *d, const Vec3 *s) {
    if (d != s) {
        d->x = s->x;
        d->y = s->y;
        d->z = s->z;
    }
}

static inline void ent_set_f6b4(Entity *e, u16 v) {
    ang_set(&e->f6b4, v);
}

static inline void ent_set_rot(Entity *e, const Rot *r) {
    int same = ang_eq(&r->x, e->rot.x) && ang_eq(&r->y, e->rot.y) && ang_eq(&r->z, e->rot.z);
    if (!same) {
        ang_set(&e->rot.x, r->x.v);
        ang_set(&e->rot.y, r->y.v);
        ang_set(&e->rot.z, r->z.v);
        e->rot_dirty = 1;
    }
}

enum {
    ID_NONE = 0xfa, /* empty entry in data_020eebb8 rows and the saved-id lists */
};

/*
 * Swaps the entities in holder slots a and b: saves each entity's position,
 * v6a0, rotation, selector, f6b6 and the ids in its items[] that differ from
 * its selector's data_020eebb8 row, recreates slot a with b's selector and
 * position and slot b with a's (func_02091b88, replacing the occupant), then
 * restores the swapped v6a0/rotation, each slot's own f6b6, re-applies the
 * saved ids crosswise via func_020063d4, restores f804 (slot b takes the
 * active slot's value), and clears f7fc on the first DS_GLOBAL(Config, data_021027f8).count slots.
 */
void game_party_swap_slots(ds_ptr self_va, s32 a, s32 b) {
    Holder *self = (self_va != 0u) ? DS_PTR(Holder, self_va) : NULL;
    ds_ptr mark;
    ds_ptr posA_va;
    ds_ptr posB_va;
    Entity *eA;
    Entity *eB;
    u8 *seltable;
    Vec3 *posA;
    Vec3 v6a0A;
    s32 itemsA[5];
    Vec3 *posB;
    Vec3 v6a0B;
    s32 itemsB[5];
    Rot rotA;
    Rot rotB;
    s32 f6b6A;
    s32 f6b6B;
    s32 a804;
    s32 c804;
    s32 selA;
    s32 selB;
    s32 i;
    u8 j;
    u32 k;
    s32 id;
    s32 slot;
    u16 cur;

    mark = ds_stack_mark();
    posA_va = ds_stack_alloc(sizeof(Vec3));
    posA = DS_PTR(Vec3, posA_va);
    posB_va = ds_stack_alloc(sizeof(Vec3));
    posB = DS_PTR(Vec3, posB_va);
    seltable = DS_PTR(u8, DS_ADDR(data_020eebb8));
    eA = DS_PTR(Entity, self->slots[a]);
    eB = DS_PTR(Entity, self->slots[b]);

    a804    = eA->f804;
    c804    = DS_PTR(Entity, self->slots[self->active])->f804;
    posA->x  = eA->pos.x;
    posA->y  = eA->pos.y;
    posA->z  = eA->pos.z;
    v6a0A.x = eA->v6a0.x;
    v6a0A.y = eA->v6a0.y;
    v6a0A.z = eA->v6a0.z;
    rotA    = eA->rot;
    selA    = eA->selector;
    f6b6A   = eA->f6b6;
    posB->x  = eB->pos.x;
    posB->y  = eB->pos.y;
    posB->z  = eB->pos.z;
    v6a0B.x = eB->v6a0.x;
    v6a0B.y = eB->v6a0.y;
    v6a0B.z = eB->v6a0.z;
    rotB    = eB->rot;
    selB    = eB->selector;
    f6b6B   = eB->f6b6;

    for (i = 0; i < 5; i++) {
        itemsA[i] = itemsB[i] = ID_NONE;
    }
    for (i = 0; i < 5; i++) {
        id = seltable[(s32) eA->selector * 5 + i];
        if (id != ID_NONE) {
            slot = func_0208da74(id);
            cur  = eA->items[(u8) slot];
            if (cur != id) {
                itemsA[slot] = cur;
            }
        }
        id = seltable[(s32) eB->selector * 5 + i];
        if (id != ID_NONE) {
            slot = func_0208da74(id);
            cur  = eB->items[(u8) slot];
            if (cur != id) {
                itemsB[slot] = cur;
            }
        }
    }

    game_party_spawn_slot_actor(self_va, a, selB, posB_va, 1);
    game_party_spawn_slot_actor(self_va, b, selA, posA_va, 1);
    func_0200b938(ds_host_to_va(&eA->f69c), 3);
    vec_set(&eA->v6a0, &v6a0B);
    vec_set(&eB->v6a0, &v6a0A);
    ent_set_rot(eA, &rotB);
    ent_set_rot(eB, &rotA);
    ent_set_f6b4(eA, rotB.y.v);
    ent_set_f6b4(eB, rotA.y.v);
    eA->f6b6 = f6b6A;
    eB->f6b6 = f6b6B;

    for (j = 0; j < 5; j++) {
        if (itemsB[j] != ID_NONE) {
            func_020063d4(self->slots[a], itemsB[j], 0);
        }
        if (itemsA[j] != ID_NONE) {
            func_020063d4(self->slots[b], itemsA[j], 0);
        }
    }
    func_02004800(self->slots[a]);
    func_02004800(self->slots[b]);
    eA->f804 = a804;
    eB->f804 = c804;
    game_state_queue_slot_message(DS_ADDR(data_02102900), 0, 0x11, 0);
    func_0200ee88(self->slots[a]);
    func_0200ee88(self->slots[b]);
    for (k = 0; k < DS_GLOBAL(Config, data_021027f8).count; k++) {
        DS_PTR(Entity, self->slots[k])->f7fc = 0;
    }
    ds_stack_restore(mark);
}
