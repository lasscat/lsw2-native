/* Converted from lsw2-cpp (func_0203b4f0) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

// Partial interface: unknown virtuals retain their observed vtable slots.
// Declarations only: the original vtable remains in the ROM data.
/* Lowered decl-only C++ vtable class Entity to DS_VCALL */

void func_0203b4f0(ds_ptr self) {
    if (func_0205d060(DS_ADDR(data_021027f8), 1, DS_FIELD_R(s32, self, 0x18)) == 0 && DS_FIELD_R(u8, self, 0xd) == 1) {
        func_0203b574((s32 **) self, 0);
        DS_FIELD_W(u8, self, 0xd, 2);
        DS_FIELD_R(ds_ptr, self, 0x4)->action(0x19, 0, 1, 0);
        DS_FIELD_W(u32, DS_FIELD_R(ds_ptr, self, 0x4), 0x194, 0);
        DS_FIELD_W(u32, DS_FIELD_R(ds_ptr, self, 0x4), 0x64, 0);
    }
}
