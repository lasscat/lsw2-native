/* Converted from lsw2-cpp (func_0201ef28) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

// Partial interface: unknown virtuals retain their observed vtable slots.
// Declarations only: the original vtable remains in the ROM data.
/* Lowered decl-only C++ vtable class Entity to DS_VCALL */

ds_ptr func_0201ef28(ds_ptr self, u32 arg) {
    func_02011384(self, arg);
    DS_FIELD_W(u32, self, 0x0, (u32) DS_ADDR(data_020fd400));
    if (arg == 0xb || arg == 0xc || arg == 0x24 || arg == 0xd || arg == 0x25 || arg - 0x189 <= 2) {
        DS_VCALL(self, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), self, 0x8a, 1, 1, 0);
        DS_FIELD_W(u8, self, 0x1bc, 1);
    }
    if (arg == 0xb || arg == 0xc || arg == 0xd || arg - 0x189 <= 2) {
        DS_FIELD_R(u32, self, 0x8) &= ~0x1000000;
    }
    DS_FIELD_W(u32, self, 0x218, 0x190);
    DS_FIELD_W(u32, self, 0x21c, 0);
    return self;
}
