/* Converted from lsw2-cpp (func_020af864) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

// Partial interface: unknown virtuals retain their observed vtable slots.
// Declarations only: the original vtable remains in the ROM data.
// Slot 0x04 returns a pointer to another object of the same hierarchy.
/* Lowered decl-only C++ vtable class Owner to DS_VCALL */

void func_020af864(ds_ptr self, u32 val) {
    DS_FIELD_W(u8, self, 0x6f4, val);
    DS_FIELD_W(u8, DS_VCALL(self, 0x04u, ds_ptr (*)(ds_ptr), self), 0x6d, val);
    DS_FIELD_W(u8, DS_VCALL(self, 0x04u, ds_ptr (*)(ds_ptr), self), 0x6e, 0);
}
