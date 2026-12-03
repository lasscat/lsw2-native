/* Converted from lsw2-cpp (func_0201e6dc) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

// Partial interface: unknown virtuals retain their observed vtable slots.
// Declarations only: the original vtable remains in the ROM data.
/* Lowered decl-only C++ vtable class Entity to DS_VCALL */

void func_0201e6dc(ds_ptr self, s32 a) {
    if (a != 3) {
        return;
    }
    DS_FIELD_W(u8, self, 0x1bc, 3);
    DS_VCALL(self, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), self, 0x58, 0, 1, 0);
    u32 v = DS_FIELD_R(u32, self, 0x148);
    v     = v ? (u32) DS_FIELD_R(u16, DS_FIELD_R(u32, v, 8), 4) << 12 : 0;
    // The original keeps the range value in a stack slot next to the call.
    volatile u32 range = v - 0x1000;
    func_0209f948(self + 0xd4, v - 0x1000);
}
