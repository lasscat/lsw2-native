/* Converted from lsw2-cpp (func_0206113c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

// Matched C helpers (keeps the plain ROM entry names).

// List node: the item followed by the next-node pointer.
typedef struct ListNode6113C {
    s32 item;
    ds_ptr next;} ListNode6113C;

// Partial interface: unknown virtuals retain their observed vtable slots.
// Declarations only: the original vtable remains in the ROM data.
typedef struct ActorList {
    ds_ptr vtable;
    ds_ptr field04;} ActorList;

void func_0206113c(ds_ptr obj, s32 flags) {
    if ((flags & 1) == 0) {
        return;
    }
    ListNode6113C *node = obj->field04;
    while (node != 0) {
        s32 item = node->item;
        node     = node->next;
        if (item != 0) {
            func_02062048(item);
            func_0205e84c(item);
        }
    }
    DS_VCALL(obj, 0x18u, void (*)(ds_ptr), obj);
}
