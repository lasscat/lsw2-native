/* Converted from lsw2-cpp (func_020aa7c0) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

// Partial interface: unknown virtuals retain their observed vtable slots.
// Declarations only: the original vtable remains in the ROM data.
//
class NodeAA7C0;

// Polymorphic sub-object embedded at offset 0x394 of the owner.  Slot 0x14
// returns a pointer that gates the whole function, slot 0x0c takes the node.
/* Lowered decl-only C++ vtable class SubAA7C0 to DS_VCALL */

// Three word payload copied into the node.
class PayloadAA7C0 {
public:
    u32 a;
    u32 b;
    u32 c;
};

// Node: payload pointer at 0x00, inline payload at 0x04, fields up to 0x24.
class NodeAA7C0 {
public:
    PayloadAA7C0 *head; // Offset 0x00.
    PayloadAA7C0 data;  // Offset 0x04.
    u32 f10;
    u32 f14;
    u32 f18;
    s32 f1c;
    u32 f20;
    u32 f24;
};

void func_020aa7c0(ds_ptr self, ds_ptr node) {
    ds_ptr sub = (ds_ptr)(self + 0x394);
    if (DS_VCALL(sub, 0x14u, ds_ptr (*)(ds_ptr), sub) == 0) {
        return;
    }
    node->f24       = 4;
    PayloadAA7C0 *p = node->head;
    if (p != 0 && &node->data != p) {
        node->data.a = p->a;
        node->data.b = p->b;
        node->data.c = p->c;
    }
    node->head = &node->data;
    if (node->f1c > 0x3000) {
        return;
    }
    DS_VCALL(sub, 0x0cu, void (*)(ds_ptr, ds_ptr), sub, node);
    func_0205e84c((s32) node);
}
