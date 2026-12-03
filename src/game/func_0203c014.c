/* Converted from lsw2-cpp (func_0203c014) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

// Partial interface: unknown virtuals retain their observed vtable slots.
// Declarations only: the original vtable remains in the ROM data.
/* Lowered decl-only C++ vtable class Entity to DS_VCALL */

// The constructed object: the entity it belongs to lives at offset 0x4.
class Owner3C014 {
public:
    ds_ptr vptr;       // Offset 0x00.
    ds_ptr entity;   // Offset 0x04.
    u8 pad08[8];      // Offset 0x08.
    void *node;       // Offset 0x10.
};

// The node that is allocated and linked to the owner.
class Node3C014 {
public:
    ds_ptr vptr;      // Offset 0x00.
    u32 unk04;       // Offset 0x04.
    ds_ptr entity;  // Offset 0x08.
    Owner3C014 *owner;    // Offset 0x0c.
    u32 unk10;       // Offset 0x10.
    u32 unk14;       // Offset 0x14.
    u8 unk18;        // Offset 0x18.
};

ds_ptr func_0203c014(ds_ptr self, ds_ptr e) {
    self->vptr                 = DS_ADDR(data_020fdbc4);
    self->entity               = e;
    DS_FIELD_W(u8, self, 0xc, 0);
    DS_FIELD_W(u8, self, 0xd, 0);
    self->vptr                 = DS_ADDR(data_020fe1b0);
    Node3C014 *node            = (Node3C014 *) func_0205e824(0x1c);
    if (node != 0) {
        node->vptr   = 0;
        node->unk04  = 0;
        node->owner  = self;
        node->unk10  = 0;
        node->unk14  = 0;
        node->unk18  = 0;
        node->entity = self->entity;
    }
    self->node                            = node;
    DS_FIELD_W(u32, self->entity, 0x690, (u32) self);
    DS_VCALL(e, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), e, 0, 1, 1, 0);
    return self;
}
