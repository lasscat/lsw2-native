/* Converted from lsw2-cpp (func_0201b1fc) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

// Partial interface: unknown virtuals retain their observed vtable slots.
// Declarations only: the original vtable remains in the ROM data.
/* Lowered decl-only C++ vtable class GapObject to DS_VCALL */

void func_0201b1fc(ds_ptr obj) {
    func_0201b614(obj, 1);
    DS_VCALL(obj, 0x18u, void (*)(ds_ptr), obj);
    if (DS_FIELD_R(u8, obj, 0x45) & 0x10) {
        DS_FIELD_R(u32, obj, 0x10) |= 0x10000000;
        DS_VCALL(obj, 0x18u, void (*)(ds_ptr), obj);
        DS_FIELD_R(u32, obj, 0x10) &= ~0x10000000;
    }
}
