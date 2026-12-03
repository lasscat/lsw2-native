/* Converted from lsw2-cpp (func_02028894) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

// Partial interface: unknown virtuals retain their observed vtable slots.
// Declarations only: the original vtable remains in the ROM data.
/* Lowered decl-only C++ vtable class Tile to DS_VCALL */

typedef struct Link {
    u32 next; // 0x00.
    u32 prev; // 0x04.} Link;

typedef struct Obj28894 {
    u32 base;   // 0x00.
    u32 index;  // 0x04.
    Link link;  // 0x08.
    u32 field10;
    u32 field14;
    u32 field18;
    u32 field1c;} Obj28894;

typedef struct Global {
    u8 pad[0xa90];
    ds_ptr field0a90; // 0xa90.} Global;

ds_ptr func_02028894(ds_ptr self_va, u32 a1, u32 a2, s32 a3, u32 a4, u32 a5) {
    Obj28894 *self = (self_va != 0u) ? DS_PTR(Obj28894, self_va) : NULL;
    self->base  = a1;
    self->index = a2;
    u32 *link   = (u32 *) a4;
    if (link != 0) {
        link = (u32 *) ((u8 *) link + 4);
    }
    Link *l = &self->link;
    if (link != 0) {
        l->next = (u32) link;
        l->prev = *link;
        *link   = (u32) &l->next;
    } else {
        l->next = 0;
        l->prev = 0;
    }
    self->field10 = a5;
    self->field14 = 0;
    self->field18 = 0;
    self->field1c = 0x14;
    func_0200c724(self->base, 0x152, self->index, (s8) a3);
    u32 addr   = self->base + self->index * 0x28;
    ds_ptr tile = *(ds_ptr *) (addr + 0x1d0);
    int i;
    u8 *p = DS_GLOBAL(Global, data_020eb7b8).field0a90;
    for (i = 0; i < 2; i++) {
        DS_VCALL(tile, 0x08u, void (*)(ds_ptr, ds_ptr, u32, u32, u32), tile, p, 1, 1, 0);
        p += 0xa;
    }
    self->field18 = func_020b95bc(0x35, self->base);
    return self;
}
