/* Converted from lsw2-cpp (func_020aaa48) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct Caaa48Node {
    ds_ptr data;
    ds_ptr next;} Caaa48Node;

// Partial interface: unknown virtuals retain their observed vtable slots.
// Declarations only: the original vtable remains in the ROM data.
typedef struct Caaa48Sub {
    ds_ptr vtable;
    ds_ptr chain;} Caaa48Sub;

// The sub-object is embedded at offset 0x394 of the enclosing object; the
// leading bytes are unknown.  The chain pointer is at 0x398 of the outer object.
class Caaa48Object {
public:
    u8 unknown00[0x394];
    Caaa48Sub sub;
};

void func_020aaa48(ds_ptr obj_va) {
    Caaa48Object *obj = (obj_va != 0u) ? DS_PTR(Caaa48Object, obj_va) : NULL;
    Caaa48Node *node = obj->sub.chain;
    while (node != 0) {
        void *data = node->data;
        if (data != 0) {
            func_0205e84c(data);
        }
        node = node->next;
    }
    obj->sub.unknown18();
}
