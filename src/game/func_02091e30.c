/* Converted from lsw2-cpp (func_02091e30) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct {
    s32 x, y, z;} Vec3;

typedef struct {
    u16 v;} Ang;

typedef struct {
    Ang x, y, z, w;} Rot;

typedef struct Entity {
    u8 pad00[0x8];
    u32 flags;
    u16 mode;
    u8 pad0e[0xb0 - 0xe];
    Vec3 pos;
    u8 padbc[0xc8 - 0xbc];
    Rot rot;
    u8 rot_dirty;
    u8 padd1[0x5da - 0xd1];
    u8 f5da;
    u8 pad5db[0x69c - 0x5db];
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

/* data_020eebb8 is a DS-arena row table (5 u8 per row), read via DS_PTR. */

static inline int ang_eq(const Ang *a, Ang b) {
    return a->v == b.v;
}
static inline u16 cp(Ang h) {
    return h.v;
}
static inline void ang_set(Ang *d, u16 v) {
    Ang a;
    a.v = v;
    *d  = a;
}
static inline void ang_put(Ang *d, u16 v) {
    d->v = v;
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
        ang_put(&e->rot.x, cp(r->x));
        ang_put(&e->rot.y, cp(r->y));
        ang_put(&e->rot.z, cp(r->z));
        e->rot_dirty = 1;
    }
}

enum {
    ID_NONE  = 0xfa,   /* empty entry in data_020eebb8 rows and the saved-id lists */
    OBJ_SIZE = 0x6f8,  /* allocation size passed to func_0205e80c for the new object */
    FX_ONE   = 0x1000, /* 1.0 in 20.12 fixed point (unit scale) */
};

/*
 * Replaces the entity in holder slot idx with target. If target->mode is 1,
 * defers to the slot-swap func_020922f4 (other slot = target->f5da).
 * Otherwise: saves the slot entity's f804, position, selector, v6a0, rotation
 * and f6b6, and target's position, rotation, selector and f6b6, plus the ids
 * in each one's items[] that differ from its selector's data_020eebb8 row;
 * recreates slot idx with target's selector at target's position
 * (func_02091b88, replacing the occupant) and sets flag 2 on target; builds a
 * new object (func_020029c4, second arg 2) with the old selector from a matrix of
 * the old position/rotation at unit scale; restores v6a0 on the slot entity,
 * gives it target's rotation and the new object the old rotation (f6b4 =
 * rotation y), keeps each one's own f6b6, re-applies the saved ids crosswise
 * via func_020063d4, restores f804, and clears f7fc on the first
 * DS_GLOBAL(Config, data_021027f8).count slots.
 */

void game_party_replace_slot_entity(ds_ptr self_va, s32 idx, ds_ptr target_va) {
    Holder *self = (self_va != 0u) ? DS_PTR(Holder, self_va) : NULL;
    Entity *target = (target_va != 0u) ? DS_PTR(Entity, target_va) : NULL;
    u8 (*ids)[5] = (u8 (*)[5]) ds_va_to_host(DS_ADDR(data_020eebb8));
    ds_ptr mark;
    ds_ptr posA_va;
    ds_ptr rotA_va;
    ds_ptr scale_va;
    ds_ptr mtx_va;
    ds_ptr posT_va;
    Vec3 *posA;
    Rot *rotA;
    Vec3 *scale;
    Vec3 *posT;
    Vec3 v6a0A;
    s32 itemsA[5];
    s32 itemsT[5];
    Rot rotT;
    s32 f6b6A;
    s32 f6b6T;
    s32 a804;
    s32 selA;
    s32 selT;
    ds_ptr slot_va;
    ds_ptr obj;
    Entity *obj_ent;
    Entity *e;
    s32 i;
    u8 j;
    u32 k;
    s32 id;
    s32 slot;
    u16 cur;

    if (target->mode == 1) {
        game_party_swap_slots(self_va, idx, (s32) target->f5da);
        return;
    }
    mark = ds_stack_mark();
    posA_va  = ds_stack_alloc((u32) sizeof(Vec3));
    rotA_va  = ds_stack_alloc((u32) sizeof(Rot));
    scale_va = ds_stack_alloc((u32) sizeof(Vec3));
    mtx_va   = ds_stack_alloc((u32) (18u * sizeof(s32)));
    posT_va  = ds_stack_alloc((u32) sizeof(Vec3));
    posA  = DS_PTR(Vec3, posA_va);
    rotA  = DS_PTR(Rot, rotA_va);
    scale = DS_PTR(Vec3, scale_va);
    posT  = DS_PTR(Vec3, posT_va);

    slot_va = self->slots[idx];
    e       = DS_PTR(Entity, slot_va);
    a804    = e->f804;
    posA->x = e->pos.x;
    posA->y = e->pos.y;
    posA->z = e->pos.z;
    {
        Entity *slot_ent = e;
        selA             = (s32) slot_ent->selector;
        v6a0A.x          = slot_ent->v6a0.x;
        v6a0A.y          = slot_ent->v6a0.y;
        v6a0A.z          = slot_ent->v6a0.z;
        rotA->x          = slot_ent->rot.x;
        rotA->y          = slot_ent->rot.y;
        rotA->z          = slot_ent->rot.z;
        rotA->w          = slot_ent->rot.w;
    }
    f6b6A  = e->f6b6;
    posT->x = target->pos.x;
    posT->y = target->pos.y;
    posT->z = target->pos.z;
    rotT   = target->rot;
    selT   = (s32) target->selector;
    f6b6T  = target->f6b6;

    for (i = 0; i < 5; i++) {
        itemsA[i] = itemsT[i] = ID_NONE;
    }
    for (i = 0; i < 5; i++) {
        id = ids[selA][i];
        if (id != ID_NONE) {
            slot = func_0208da74((u32) id);
            cur  = e->items[(u8) slot];
            if (cur != id) {
                itemsA[slot] = cur;
            }
        }
        id = ids[selT][i];
        if (id != ID_NONE) {
            slot = func_0208da74((u32) id);
            cur  = target->items[(u8) slot];
            if (cur != id) {
                itemsT[slot] = cur;
            }
        }
    }

    game_party_spawn_slot_actor(self_va, idx, selT, (s32) posT_va, 1);
    target->flags |= 2;
    obj = func_0205e80c(OBJ_SIZE, 0, 4);
    if (obj != 0u) {
        scale->x = FX_ONE;
        scale->y = FX_ONE;
        scale->z = FX_ONE;
        func_020accac(mtx_va, posA_va, rotA_va, scale_va);
        obj = func_020029c4(obj, 2, (u32) selA, 0, mtx_va);
    }
    obj_ent = DS_PTR(Entity, obj);
    func_0200b938((s32) (slot_va + 0x69cu), 3);
    vec_set(&e->v6a0, &v6a0A);
    ent_set_rot(e, &rotT);
    ent_set_rot(obj_ent, rotA);
    ent_set_f6b4(e, rotT.y.v);
    ent_set_f6b4(obj_ent, rotA->y.v);
    e->f6b6     = f6b6A;
    obj_ent->f6b6 = f6b6T;

    for (j = 0; j < 5; j++) {
        if (itemsT[j] != ID_NONE) {
            func_020063d4(slot_va, (u16) itemsT[j], 0u);
        }
        if (itemsA[j] != ID_NONE) {
            func_020063d4(obj, (u16) itemsA[j], 0u);
        }
    }
    func_02004800(slot_va);
    func_02004800(obj);
    e->f804 = a804;
    game_state_queue_slot_message(DS_ADDR(data_02102900), 0, 0x11, 0);
    func_0200ee88(slot_va);
    for (k = 0; k < DS_GLOBAL(Config, data_021027f8).count; k++) {
        DS_PTR(Entity, self->slots[k])->f7fc = 0;
    }
    ds_stack_restore(mark);
}
