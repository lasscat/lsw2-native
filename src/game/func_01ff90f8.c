/* Converted from lsw2-cpp (func_01ff90f8) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

// Partial interfaces: unknown virtuals retain their observed vtable slots.
// Declarations only: the original vtables remain in the ROM data.
typedef struct Item {
    ds_ptr vtable;
    u8 pad4[8];
    u8 flags;} Item;

typedef struct NodeHead {
    ds_ptr head0;} NodeHead;

// Second base of Node (at +4): the converted pointer is what the owner receives.
typedef struct Link {
    ds_ptr item;} Link;

typedef struct Node {
    ds_ptr head0;
    ds_ptr item;} Node;

typedef struct Owner {
    ds_ptr vtable;
    u8 pad4[8];
    u16 count;} Owner;

// Recursive walk: the node returned by func_0202c710(self, first, node, 0) is
// handled first, then `node` itself, so the chain is processed back to front.
// `first` is only forwarded. For a node whose item has flag bit 0 set: pass
// the node's Link base (+4) to the owner's slot 0x28, decrement the owner's
// count, then call the item's slot 0x10 and (if non-null) slot 0x04.
void func_01ff90f8(ds_ptr self, ds_ptr first, ds_ptr node) {
    ds_ptr item;
    ds_ptr link;
    if (node == 0) {
        return;
    }
    func_01ff90f8(self, first, func_0202c710((s32)self, (s32)first, node, 0));
    item = DS_FIELD_R(ds_ptr, node, 0x4);
    if (!(DS_FIELD_R(u8, item, 0xC) & 1u)) {
        return;
    }
    link = (node != 0u) ? (ds_ptr)((u32)node + 4u) : 0u;
    DS_VCALL(self, 0x28u, void (*)(ds_ptr, ds_ptr), self, link);
    DS_FIELD_W(u16, self, 0xC, (u16)(DS_FIELD_R(u16, self, 0xC) - 1));
    DS_VCALL(item, 0x10u, void (*)(ds_ptr), item);
    if (item != 0) {
        DS_VCALL(item, 0x04u, void (*)(ds_ptr), item);
    }
}
