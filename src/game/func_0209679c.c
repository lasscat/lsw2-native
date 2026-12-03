/* Converted from lsw2-cpp (func_0209679c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

// Partial interface: unknown virtuals retain their observed vtable slots.
// Declarations only: the original vtable remains in the ROM data.
//
// Element of the child list.  The flag word at offset 0x28 is the one that
// src/auto/func_0209678c.c sets with "| 1"; only slot 0x04 is dispatched here.
/* Lowered decl-only C++ vtable class Elem9679C to DS_VCALL */

// Child list node: { element, next node, sub list }.
class Node9679C {
public:
    ds_ptr elem;  // Offset 0x00.
    Node9679C *next;  // Offset 0x04.
    Node9679C *sub;   // Offset 0x08.
};

// Owner of the child list: vtable at offset 0x00, list head at offset 0x04.
// Only slot 0x0c is dispatched here.
typedef struct Owner9679C {
    ds_ptr vtable;
    ds_ptr head;} Owner9679C;

void func_0209679c(ds_ptr self) {
    Node9679C *cur = self->head;
    while (cur != 0) {
        if ((DS_FIELD_R(u32, cur->elem, 0x28) & 1) == 1) {
            ds_ptr e = cur->elem;
            bool first   = true;
            if (cur != self->head) {
                cur   = cur->sub;
                first = false;
            }
            DS_VCALL(self, 0x0cu, void (*)(ds_ptr, ds_ptr), self, e);
            if (e != 0) {
                DS_VCALL(e, 0x04u, void (*)(ds_ptr), e);
            }
            if (first) {
                cur = self->head;
            }
        }
        if (cur != 0) {
            cur = cur->next;
        }
    }
}
