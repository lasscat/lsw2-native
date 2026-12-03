/* Converted from lsw2-cpp (func_020679f0) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

// Partial interface: unknown virtuals retain their observed vtable slots.
// Declarations only: the original vtables remain in the ROM data.
typedef struct LocalObj {
    ds_ptr vtable;
    u8 pad04[8];
    u16 field0c;
    u8 pad0e[42];} LocalObj;

// Storage of the stack object; the object is set up by func_0205d6f8.
typedef struct LocalObjFrame {
    ds_ptr vptr; // 0x00.
    u8 pad04[8];  // 0x04..0x0b.
    u16 field0c;  // 0x0c.
    u8 pad0e[42]; // 0x0e..0x37.} LocalObjFrame;

typedef struct ListEntry {
    ds_ptr ptr; // 0x00.
    ds_ptr other; // 0x04.} ListEntry;

class ListOwner {
public:
    ListEntry *items; // 0x00.
    u8 pad04;         // 0x04.
    u8 count;         // 0x05.
};

void func_020679f0(ds_ptr self_va) {
    ListOwner *self = (self_va != 0u) ? DS_PTR(ListOwner, self_va) : NULL;
    LocalObjFrame frame;
    func_0205d6f8((ds_ptr) &frame, 10);
    for (u32 i = 0; i < self->count; i++) {
        void *item = self->items[i].ptr;
        if (item != 0) {
            ((ds_ptr) &frame)->unknown08(item);
        }
    }
    if (frame.field0c != 0) {
        func_020903f0(*(void **) (DS_ADDR(data_0210930c) + 0x68), &frame, 0);
    }
    func_0205d72c((ds_ptr) &frame);
}
