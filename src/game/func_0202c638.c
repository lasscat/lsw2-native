/* Converted from lsw2-cpp (func_0202c638) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

// Partial interface: unknown virtuals retain their observed vtable slots.
// Declarations only: the original vtable remains in the ROM data.
typedef struct Actor {
    ds_ptr vtable;
    u8 field04[52];} Actor;

void func_0202c638(ds_ptr actor, ds_ptr other) {
    ds_ptr cur  = 0;
    ds_ptr head = DS_VCALL(actor, 0x34u, ds_ptr (*)(ds_ptr, ds_ptr), actor, other);
    cur         = head;
    if (head == 0) {
        return;
    }
    ds_ptr next = 0;
    do {
        next = func_0202c710(actor, head, cur, other);
        func_0202c698(actor, DS_FIELD_R(ds_ptr, cur, 4), 0);
        cur = next;
    } while (next != 0);
}
