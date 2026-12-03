/* Converted from lsw2-cpp (func_0207f504) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

class C7F504Item;

// Doubly linked node; the payload is an object with a virtual at slot 0x00.
typedef struct C7F504Node {
    ds_ptr item;
    ds_ptr next;
    ds_ptr prev;} C7F504Node;

// Partial interface: only the virtual at slot 0x00 is observed.
// Declarations only: the original vtable remains in the ROM data.
/* Lowered decl-only C++ vtable class C7F504Item to DS_VCALL */

// Raw view of the owning object: the list header is embedded at offset 0x8
// and its head pointer is at offset 0xc.
typedef struct C7F504List {
    u32 unknown00;
    u32 unknown04;
    u32 base;
    ds_ptr head;} C7F504List;

void func_0207f504(ds_ptr obj_va) {
    C7F504List *obj = (obj_va != 0u) ? DS_PTR(C7F504List, obj_va) : NULL;
    ds_ptr item;
    C7F504Node *node;
    C7F504Node *prev;

    node = obj->head;
    while (node != 0) {
        item = node->item;
        if (DS_VCALL(item, 0x00u, s32 (*)(ds_ptr), item) != 0) {
            prev = node->prev;
            func_0205d4c8(&obj->base, node);
            func_0205e84c(item);
            if (prev != 0) {
                node = prev;
            } else {
                node = obj->head;
                continue;
            }
        }
        node = node->next;
    }
}
