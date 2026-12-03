/* Converted from lsw2-cpp (func_0207f4c8) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct C7F4C8Node {
    ds_ptr data;
    ds_ptr next;} C7F4C8Node;

// Partial interface: unknown virtuals retain their observed vtable slots.
// Declarations only: the original vtable remains in the ROM data.
typedef struct C7F4C8Sub {
    ds_ptr vtable;
    ds_ptr chain;} C7F4C8Sub;

// The sub-object is embedded at offset 0x8 of the enclosing object; the two
// leading words are unknown.  The chain pointer is at 0xc of the outer object.
class C7F4C8Object {
public:
    u32 unknown00;
    u32 unknown04;
    C7F4C8Sub sub;
};

void func_0207f4c8(ds_ptr obj_va) {
    C7F4C8Object *obj = (obj_va != 0u) ? DS_PTR(C7F4C8Object, obj_va) : NULL;
    C7F4C8Node *node = obj->sub.chain;
    while (node != 0) {
        func_0205e84c(node->data);
        node = node->next;
    }
    obj->sub.unknown18();
}
