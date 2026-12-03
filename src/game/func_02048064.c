/* Converted from lsw2-cpp (func_02048064) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

// Partial interface: unknown virtuals retain their observed vtable slots.
// Declarations only: the original vtable remains in the ROM data.
/* Lowered decl-only C++ vtable class Entity to DS_VCALL */

void func_02048064(ds_ptr self) {
    // The entity pointer is re-read from self after each store, as in the original.
    DS_FIELD_R(u32, DS_FIELD_R(ds_ptr, self, 0x4), 0x8) |= 0x200;
    u16 state = DS_FIELD_R(u16, DS_FIELD_R(ds_ptr, self, 0x4), 0x182);
    if (state >= 0x21 && state <= 0x26) {
        DS_FIELD_R(ds_ptr, self, 0x4)->action(state + 0x15, 0, 1, 0);
    } else {
        DS_FIELD_R(ds_ptr, self, 0x4)->action(func_02062ae4(5) + 0x3c, 0, 1, 0);
    }
}
