/* Converted from lsw2-cpp (func_020329a4) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

// Partial interface: unknown virtuals retain their observed vtable slots.
// Declarations only: the original vtable remains in the ROM data.
/* Lowered decl-only C++ vtable class Entity to DS_VCALL */

void func_020329a4(ds_ptr self) {
    DS_FIELD_R(u32, DS_FIELD_R(ds_ptr, self, 0x4), 0x8) |= 0x200;
    DS_FIELD_R(ds_ptr, self, 0x4)->action(0, 1, 0, 0);
    if (DS_FIELD_R(u8, self, 0x1c) == 0) {
        return;
    }
    DS_FIELD_W(u32, self, 0x10, func_0202cb68((u8 *) DS_FIELD_R(ds_ptr, self, 0x4) + 0x5e0));
    DS_FIELD_W(u32, self, 0x14, func_0202cb7c((u8 *) DS_FIELD_R(ds_ptr, self, 0x4) + 0x5e0));
}
