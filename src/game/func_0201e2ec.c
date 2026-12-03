/* Converted from lsw2-cpp (func_0201e2ec) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

// Partial interface: unknown virtuals retain their observed vtable slots.
// Declarations only: the original vtable remains in the ROM data.
/* Lowered decl-only C++ vtable class Entity to DS_VCALL */

ds_ptr func_0201e2ec(ds_ptr self, u32 arg) {
    func_02011384(self, arg);
    DS_FIELD_W(u32, self, 0x0, DS_ADDR(data_020fd330));
    if (arg == 0x86 || arg == 0x146) {
        DS_FIELD_W(u8, self, 0x1bc, 0);
        DS_FIELD_W(u8, self, 0x216, 1);
    } else {
        DS_FIELD_W(u8, self, 0x1bc, 1);
        DS_FIELD_W(u8, self, 0x216, 0);
    }
    DS_FIELD_W(u16, self, 0x1be, 0x96);
    DS_FIELD_W(u32, self, 0x84, 0x16);
    DS_FIELD_W(u32, self, 0x14, (u32) &func_0201e67c);
    DS_FIELD_W(u32, self, 0x18, (u32) &func_0201e5d8);
    DS_VCALL(self, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), self, 0, 0, 1, 0);
    if (arg == 0x9a) {
        DS_FIELD_R(u16, self, 0x1a8) |= 0x1000;
    }
    return self;
}
