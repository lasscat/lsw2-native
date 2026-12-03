/* Converted from lsw2-cpp (func_0201fb68) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

// Partial interface: unknown virtuals retain their observed vtable slots.
// Declarations only: the original vtable remains in the ROM data.
/* Lowered decl-only C++ vtable class Entity to DS_VCALL */

// Base constructor: the caller only passes the object and the type id.
ds_ptr func_0201fb68(ds_ptr self, s32 type) {
    func_02011384(self, type);
    // The derived class vtable stays in the ROM data, so the vptr is set by hand.
    DS_FIELD_W(ds_ptr, self, 0, (s32 *) DS_ADDR(data_020fd4d0));
    if (type == 0xb1) {
        DS_VCALL(self, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), self, 0, 1, 1, 0);
        DS_VCALL(self, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), self, 0x8a, 0, 1, 0);
        DS_VCALL(self, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), self, 0x78, 0, 1, 0);
        DS_FIELD_W(u8, self, 0x1bc, 1);
    }
    return self;
}
