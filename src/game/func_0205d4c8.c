/* Converted from lsw2-cpp (func_0205d4c8) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

// Partial interface: unknown virtuals retain their observed vtable slots.
// Declarations only: the original vtable remains in the ROM data.
//
// The class is the one whose vtable address point is data_020fe614
// (slots 0x00..0x2c); only the slots actually dispatched here are named.
/* Lowered decl-only C++ vtable class Entity5D to DS_VCALL */

void func_0205d4c8(ds_ptr obj, ds_ptr arg) {
    DS_VCALL(obj, 0x28u, void (*)(ds_ptr, ds_ptr), obj, arg);
    DS_FIELD_R(u16, obj, 0xc) -= 1;
}
