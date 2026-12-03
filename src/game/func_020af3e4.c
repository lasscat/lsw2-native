/* Converted from lsw2-cpp (func_020af3e4) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

// Partial interface: unknown virtuals retain their observed vtable slots.
// Declarations only: the original vtable remains in the ROM data.
// Slot 0x04 returns a pointer to another object of the same hierarchy.
/* Lowered decl-only C++ vtable class Owner to DS_VCALL */

void func_020af3e4(ds_ptr self) {
    ds_ptr o                              = DS_VCALL(self, 0x04u, ds_ptr (*)(ds_ptr), self);
    DS_FIELD_W(u8, o, 0x6e, DS_FIELD_R(u8, o, 0x6e) + 1);
    u32 i                                 = DS_FIELD_R(u8, self, 0x6ae) & 7;
    DS_FIELD_W(u32, self, 0x6b8 + i * 8, DS_FIELD_R(u32, self, 0x6a0));
    DS_FIELD_W(u16, self, 0x6b4 + i * 8, DS_FIELD_R(u16, self, 0x6a8));
}
