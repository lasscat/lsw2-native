/* Converted from lsw2-cpp (func_0205d8e0) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

// Partial interface: unknown virtuals retain their observed vtable slots.
// Declarations only: the original vtable remains in the ROM data.
//
// This is the class whose vtable address point is data_020fe65c
// (slots 0x00..0x38); only the slots actually dispatched are named.
/* Lowered decl-only C++ vtable class Entity83C to DS_VCALL */

void func_0205d8e0(ds_ptr obj, ds_ptr arg) {
    void *q = DS_VCALL(obj, 0x34u, ds_ptr (*)(ds_ptr, ds_ptr), obj, arg);
    if (q != 0) {
        q = (void *) ((u8 *) q + 4);
    }
    if (q == 0) {
        return;
    }
    DS_VCALL(obj, 0x28u, void (*)(ds_ptr, ds_ptr), obj, q);
    DS_FIELD_R(u16, obj, 0xc) -= 1;
}
