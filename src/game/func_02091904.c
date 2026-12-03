/* Converted from lsw2-cpp (func_02091904) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct Pos {
    u8 pad0[0x14];
    s32 x, y, z; // 0x14} Pos;

// Declaration-only interface: slot 1 is the observed release call.
typedef struct Entity {
    ds_ptr vtable;
    u8 pad4[0x1c];
    ds_ptr pos;} Entity;

typedef struct Owner {
    u8 pad0[0x384];
    s32 tag; // 0x384} Owner;

typedef struct Actor {
    u8 pad0[0x20];
    ds_ptr pos; // 0x20
    u8 pad24[0x8c - 0x24];
    u8 extra[4]; // 0x8c
    u8 pad90[0x190 - 0x90];
    ds_ptr info; // 0x190} Actor;

typedef struct Game {
    u8 pad0[0x4c];
    ds_ptr actors[7]; // 0x4c
    ds_ptr owner; // 0x68} Game;

typedef struct Entry {
    u16 id;
    u8 rest[22];} Entry;

typedef struct V3 {
    s32 x, y, z;} V3;

typedef struct Box {
    V3 a, b;} Box;

typedef struct Row {
    u8 pad0[4];
    u16 key; // 4
    u16 pad6;} Row;

inline void Release(ds_ptr e) {
    if (e != 0) {
        DS_VCALL(e, 0x04u, void (*)(ds_ptr), e);
    }
}

// C++ exception (docs/exceptions.md, constructors/operator new): the binary shows the game's operator new
// (func_0205e80c) followed by the vptr constructor func_0200ff50 behind the null check, and a virtual
// release call (vtable slot 1) on the result at every exit. Spelled with plain names; Entity has
// declaration-only virtuals, so no vtable/RTTI/.ctor/.init/.data is emitted (.text only).

s32 func_02091904(ds_ptr self_va, s32 idx, s32 kind) {
    Game *self = (self_va != 0u) ? DS_PTR(Game, self_va) : NULL;
    Actor *a = self->actors[idx];
    ds_ptr e;
    s32 id   = DS_ADDR(data_020ef57c)[kind].id;
    Row *row = func_02010c0c(DS_ADDR(data_020eb7b8)[id], 0);
    if (row->key == *(u16 *) (a->info + 0x28)) {
        return 1;
    }
    e = (ds_ptr) func_0205e80c(0x1bc, 0, 4);
    if (e != 0) {
        e = func_0200ff50(e, 1, id, data_027e02a4, a->extra);
    }
    Pos *p = a->pos;
    Pos *q = e->pos;
    if (q->x <= p->x && q->y <= p->y && q->z <= p->z) {
        Release(e);
        return 1;
    }
    if (func_01ffa188(a, q, DS_ADDR(data_020ff9b4))) {
        Release(e);
        return 0;
    }
    Box box;
    func_0204c5fc(&box, (V3 *) ((u8 *) q + 4), (V3 *) ((u8 *) q + 20));
    Release(e);
    return func_0204c8a8(self->owner->tag, box) == 0;
}
