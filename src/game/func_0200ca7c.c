/* Converted from lsw2-cpp (func_0200ca7c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

// Partial interface: unknown virtuals retain their observed vtable slots.
// Declarations only: the original vtable remains in the ROM data.
/* Lowered decl-only C++ vtable class Entity to DS_VCALL */

ds_ptr func_0200ca7c(ds_ptr self, s32 a1, s32 a2, s32 a3) {
    func_0200fe94(self, 0x8000, a1, a2, a3);
    // The derived class vtable stays in the ROM data, so the vptr is set by hand.
    DS_FIELD_W(ds_ptr, self, 0, (s32 *) DS_ADDR(data_020fce90));
    DS_VCALL(self, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), self, 0x35, 0, 1, 0);
    return self;
}
