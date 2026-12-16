/* Converted from lsw2-cpp (func_02089e60) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct {
    s32 x, y, z;} Vec3;

typedef struct {
    Vec3 pos;
    s32 id;
    u8 key0;
    u8 key1;
    u8 mode;
    u8 arg;
    u32 pad;} Entry;

typedef struct {
    u8 pad0[0x18];
    s32 order;
    u8 pad1c[0x40 - 0x1c];} Slot;

typedef struct {
    u16 first;
    s16 end;
    u8 pad4[4];
    s8 id;
    u8 active;} Zone;

typedef struct {
    Entry entries[360];
    Slot slots[4];
    u8 pad22c0[0x2860 - 0x22c0];
    s32 counter;
    u8 pad2864[4];
    s32 f_2868;
    u8 pad286c[0x28c4 - 0x286c];
    Zone zones[7];
    s8 cur;
    u8 pad290b[0x2a68 - 0x290b];
    u8 busy;} Self;

typedef struct Node {
    s32 value;
    ds_ptr next;} Node;

typedef struct {
    u8 pad0[0x394];
    ds_ptr list;} Level;

typedef struct {
    u8 pad0[0x1b4];
    s32 order;} Ent;

typedef struct {
    u8 pad0[0x4c];
    ds_ptr ents[4];
    u8 pad5c[0x68 - 0x5c];
    ds_ptr level;} Globals;

typedef struct {
    u8 pad0[4];
    ds_ptr list;
    u8 pad8[0x30];} Row;

/* Byte offsets into Self used by the raw slot/zone accesses below. */
enum {
    SLOT_SIZE      = 0x40,         /* sizeof(Slot) */
    SLOT_ORDER_OFS = 0x21d8,  /* slots[0].order */
    ZONE_SIZE      = 10,           /* sizeof(Zone) */
    ZONE_FIRST_OFS = 0x28c4,  /* zones[0].first */
    ZONE_END_OFS   = 0x28c6     /* zones[0].end */
};

/*
 * Per-frame update, bracketed by func_02001688(0) / func_020016c0().
 * With no current zone (cur == -1) only slots 0 and 1 are refreshed with
 * zone -1. Otherwise: pick a zone (func_0208a5b4) and, if it is valid, not
 * busy and active, enter it (func_0208a114); refresh all 4 slots; give each
 * slot that has an entity an order number from self->counter the first time
 * (order == -1) and copy it to the entity. If the zone is still usable, mark
 * the entries reached from the two node lists in seen[] (func_0208a738) and
 * call func_0208a60c for every entry index in the zone's [first, end) range
 * that was not seen; otherwise clear busy. Finally publish self->counter to
 * DS_GLOBAL(s32, data_02101ad4).
 */
void func_02089e60(ds_ptr self_va) {
    Self *self = DS_PTR(Self, self_va);
    ds_ptr seen_va;
    ds_ptr mark;
    ds_ptr node_va;
    s8 zone;
    u8 i;
    u16 k;

    if (self->cur == -1) {
        func_0208a31c(self_va, 0, -1);
        func_0208a31c(self_va, 1, -1);
        return;
    }
    game_state_push_slot(0);
    zone = func_0208a5b4(self_va);
    if (zone != -1 && self->busy == 0 && self->zones[zone].active != 0) {
        func_0208a114(self_va, zone);
    }
    func_02085638(DS_ADDR(data_02104d94), self->f_2868);
    for (i = 0; i < 4; i++) {
        func_0208a31c(self_va, i, zone);
    }
    for (i = 0; i < 4; i++) {
        ds_ptr ent_va = DS_FIELD_R(ds_ptr, DS_ADDR(data_0210930c),
                                  0x4c + (u32) i * 4u);
        ds_ptr slot_va = (ds_ptr) ((u32) self_va + (u32) i * SLOT_SIZE
                                   + SLOT_ORDER_OFS);
        if (ent_va != 0u) {
            if (DS_FIELD_R(s32, slot_va, 0) == -1) {
                DS_FIELD_W(s32, slot_va, 0, self->counter);
                self->counter++;
            }
            DS_FIELD_W(s32, ent_va, 0x1b4, DS_FIELD_R(s32, slot_va, 0));
        }
    }
    if (zone == -1 || self->busy != 0 || self->zones[zone].active == 0) {
        game_state_pop_slot();
        self->busy = 0;
        return;
    }

    /* seen[0x168] is passed to both callees as a DS address (ARM sp+0). */
    mark = ds_stack_mark();
    seen_va = ds_stack_alloc(360u);
    func_0205e624(seen_va, 0u, 360u);

    if (zone != -1) {
        ds_ptr row_va = (ds_ptr) (DS_ADDR(data_021019f4)
                                  + (u32) DS_GLOBAL(s32, data_027e02a4) * 56u);
        ds_ptr level_va;

        for (node_va = DS_FIELD_R(ds_ptr, row_va, 4);
             node_va != 0u;
             node_va = DS_FIELD_R(ds_ptr, node_va, 4)) {
            func_0208a738(self_va, zone,
                          DS_FIELD_R(ds_ptr, node_va, 0), seen_va);
        }
        level_va = DS_FIELD_R(ds_ptr, DS_ADDR(data_0210930c), 0x68);
        for (node_va = DS_FIELD_R(ds_ptr, level_va, 0x394);
             node_va != 0u;
             node_va = DS_FIELD_R(ds_ptr, node_va, 4)) {
            func_0208a738(self_va, zone,
                          DS_FIELD_R(ds_ptr, node_va, 0), seen_va);
        }
        for (k = DS_FIELD_R(u16, self_va, (u32) zone * ZONE_SIZE + ZONE_FIRST_OFS);
             (s32) k < DS_FIELD_R(s16, self_va, (u32) zone * ZONE_SIZE + ZONE_END_OFS);
             k = (u16) (k + 1u)) {
            if (DS_FIELD_R(u8, seen_va, k) == 0u) {
                func_0208a60c(self_va, k);
            }
        }
    }
    DS_GLOBAL(s32, data_02101ad4) = self->counter;
    game_state_pop_slot();
    ds_stack_restore(mark);
}
