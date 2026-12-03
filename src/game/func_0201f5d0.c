/* Converted from lsw2-cpp (func_0201f5d0) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

// Partial interface: unknown virtuals retain their observed vtable slots.
// Declarations only: the original vtable remains in the ROM data.
/* Lowered decl-only C++ vtable class Entity to DS_VCALL */

// Base constructor: the caller only passes the object and the type id.
// The type table is read-only, so the vptr store cannot alias it.
ds_ptr func_0201f5d0(ds_ptr self, s32 type) {
    func_02011384(self, type);
    // The derived class vtable stays in the ROM data, so the vptr is set by hand.
    DS_FIELD_W(ds_ptr, self, 0, (s32 *) DS_ADDR(data_020fd468));
    s32 entry                      = DS_FIELD_R(s32, DS_ADDR(data_020f03b4), type << 4);
    if (entry == 0x200000) {
        DS_FIELD_W(u8, self, 0x1bc, 1);
        DS_VCALL(self, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), self, 0, 1, 1, 0);
        DS_FIELD_R(u16, self, 0x14e) &= ~1;
    }
    if (type == 0xc6) {
        DS_VCALL(self, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), self, 0x8a, 0, 1, 0);
    }
    return self;
}
