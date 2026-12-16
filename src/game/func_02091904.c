/* Converted from lsw2-cpp (func_02091904) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct Pos {
    u8 pad0[0x14];
    s32 x, y, z;
} Pos; // 0x14

// Declaration-only interface: slot 1 is the observed release call.
typedef struct Entity {
    ds_ptr vtable;
    u8 pad4[0x1c];
    ds_ptr pos;
} Entity;

typedef struct Owner {
    u8 pad0[0x384];
    s32 tag;
} Owner; // 0x384

typedef struct Actor {
    u8 pad0[0x20];
    ds_ptr pos; // 0x20
    u8 pad24[0x8c - 0x24];
    u8 extra[4]; // 0x8c
    u8 pad90[0x190 - 0x90];
    ds_ptr info; // 0x190
} Actor;

typedef struct Game {
    u8 pad0[0x4c];
    ds_ptr actors[7]; // 0x4c
    ds_ptr owner; // 0x68
} Game;

typedef struct Entry {
    u16 id;
    u8 rest[22];
} Entry;

typedef struct V3 {
    s32 x, y, z;
} V3;

typedef struct Box {
    V3 a, b;
} Box;

typedef struct Row {
    u8 pad0[4];
    u16 key; // 4
    u16 pad6;
} Row;

// C++ exception (docs/exceptions.md, constructors/operator new): the binary shows the game's operator new
// (func_0205e80c) followed by the vptr constructor func_0200ff50 behind the null check, and a virtual
// release call (vtable slot 1) on the result at every exit. Spelled with plain names; Entity has
// declaration-only virtuals, so no vtable/RTTI/.ctor/.init/.data is emitted (.text only).

s32 game_party_check_swap_fit(ds_ptr self_va, s32 idx, s32 kind) {
    Game *self = (self_va != 0u) ? DS_PTR(Game, self_va) : NULL;
    ds_ptr a_va = self->actors[idx];
    Actor *a = DS_PTR(Actor, a_va);
    ds_ptr e;
    ds_ptr q_va;
    s32 id   = (s32) DS_FIELD_R(u16, DS_ADDR(data_020ef57c), (u32) kind * 24u);
    Row *row = DS_PTR(Row, (ds_ptr) func_02010c0c(DS_ADDR(data_020eb7b8) + (u32) id * 8u, 0));
    ds_ptr mark = ds_stack_mark();
    ds_ptr box_va = ds_stack_alloc(sizeof(Box));
    s32 ret;

    if (row->key == DS_FIELD_R(u16, a->info, 0x28u)) {
        ds_stack_restore(mark);
        return 1;
    }
    e = func_0205e80c(0x1bcu, 0u, 4);
    if (e != 0u) {
        e = func_0200ff50(e, 1, id, (s32) DS_GLOBAL(s32, data_027e02a4), (s32) (a_va + 0x8cu));
    }
    {
        Pos *p = DS_PTR(Pos, a->pos);

        q_va = DS_FIELD_R(ds_ptr, e, 0x20u);
        {
            Pos *q = DS_PTR(Pos, q_va);

            if (q->x <= p->x && q->y <= p->y && q->z <= p->z) {
                if (e != 0u) {
                    DS_VCALL(e, 0x04u, void (*)(ds_ptr), e);
                }
                ds_stack_restore(mark);
                return 1;
            }
        }
    }
    if (func_01ffa188(a_va, q_va, DS_ADDR(data_020ff9b4)) != 0u) {
        if (e != 0u) {
            DS_VCALL(e, 0x04u, void (*)(ds_ptr), e);
        }
        ds_stack_restore(mark);
        return 0;
    }
    func_0204c5fc(box_va, (s32) (q_va + 4u), (s32) (q_va + 20u));
    if (e != 0u) {
        DS_VCALL(e, 0x04u, void (*)(ds_ptr), e);
    }
    ret = func_0204c8a8((ds_ptr) DS_FIELD_R(s32, self->owner, 0x384u), box_va) == 0;
    ds_stack_restore(mark);
    return ret;
}
