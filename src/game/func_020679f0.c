/* Converted from lsw2-cpp (func_020679f0) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

// Partial interface: unknown virtuals retain their observed vtable slots.
// Declarations only: the original vtables remain in the ROM data.
typedef struct LocalObj {
    ds_ptr vtable;
    u8 pad04[8];
    u16 field0c;
    u8 pad0e[42];
} LocalObj;

// Storage of the stack object; the object is set up by func_0205d6f8.
typedef struct LocalObjFrame {
    ds_ptr vptr; // 0x00.
    u8 pad04[8];  // 0x04..0x0b.
    u16 field0c;  // 0x0c.
    u8 pad0e[42]; // 0x0e..0x37.
} LocalObjFrame;

typedef struct ListEntry {
    ds_ptr ptr; // 0x00.
    ds_ptr other; // 0x04.
} ListEntry;

typedef struct ListOwner {
    ds_ptr items; // 0x00.
    u8 pad04;     // 0x04.
    u8 count;     // 0x05.
} ListOwner;

void func_020679f0(ds_ptr self_va) {
    ds_ptr mark = ds_stack_mark();
    ds_ptr frame_va = ds_stack_alloc(0x38u);
    LocalObjFrame *frame = DS_PTR(LocalObjFrame, frame_va);
    ds_ptr items_va = DS_FIELD_R(ds_ptr, self_va, 0x0u);
    u32 i;

    func_0205d6f8(frame_va, 10);
    for (i = 0; i < DS_FIELD_R(u8, self_va, 0x5u); i++) {
        ds_ptr item = DS_FIELD_R(ds_ptr, items_va, (u32) i * 8u);

        if (item != 0u) {
            DS_VCALL(frame_va, 0x8u, void (*)(ds_ptr, ds_ptr), frame_va, item);
        }
    }
    if (frame->field0c != 0) {
        func_020903f0(DS_FIELD_R(ds_ptr, DS_ADDR(data_0210930c), 0x68u), frame_va, 0);
    }
    func_0205d72c(frame_va);
    ds_stack_restore(mark);
}
