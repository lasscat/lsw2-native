/* Converted from lsw2-cpp (func_0202c0cc) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

// Partial interface: unknown virtuals retain their observed vtable slots.
// Declarations only: the original vtable remains in the ROM data.
typedef struct Actor {
    ds_ptr vtable;
    u8 field04[52];} Actor;

void func_0202c0cc(ds_ptr actor, ds_ptr other) {
    if (other != 0) {
        if (DS_VCALL(actor, 0x34u, ds_ptr (*)(ds_ptr, ds_ptr), actor, other) != 0) {
            func_0202c638(actor, other);
        }
    } else {
        ds_ptr found = func_0202c0b0(actor);
        if (found != 0) {
            func_0202c638(actor, found);
        }
    }
}
