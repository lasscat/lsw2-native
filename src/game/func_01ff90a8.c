/* Converted from lsw2-cpp (func_01ff90a8) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct Owner {
    u8 pad0[4];
    ds_ptr link4;   /* points 4 bytes past the start of the first list node */
    u8 pad8[0x10];
    ds_ptr child18; /* child object; func_0202c218 calls its vtable slot 3 */
} Owner;

enum {
    NODE_LINK_OFFSET = 4, /* offset of the link field inside a list node */
};

/* If the owner's list at +4 is non-empty, passes its first node to
 * func_01ff90f8. If the list is empty afterwards and a child exists at
 * +0x18, calls func_0202c698 on that child with flag 1. */
void func_01ff90a8(ds_ptr self_va) {
    Owner *self = DS_PTR(Owner, self_va);
    ds_ptr node = self->link4;
    if (node != 0u) {
        node -= NODE_LINK_OFFSET;
    }
    if (node == 0u) {
        return;
    }
    func_01ff90f8(self_va, node, node);
    if (self->link4 == 0u && self->child18 != 0u) {
        func_0202c698(self_va, self->child18, 1);
    }
}
