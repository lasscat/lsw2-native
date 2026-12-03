/* Converted from lsw2-cpp (func_020bdf38) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

// Partial interface: unknown virtuals retain their observed vtable slots.
// Declarations only: the original vtable stays in the ROM data.
//
// ObjBDF38: the object's primary vtable is at 0x02101140 (address point).
//   slot 0x00 -> a virtual with no arguments
//   slot 0x04 -> a virtual with no arguments
//   slot 0x08 -> this function
/* Lowered decl-only C++ vtable class ObjBDF38 to DS_VCALL */

// Plain helpers; the original calls them directly.

ds_ptr func_020bdf38(ds_ptr self, ds_ptr arg1) {
    u32 *p                       = (u32 *) func_020bd700(self, arg1);
    DS_FIELD_W(u32, self, 0x68, p[0]);
    DS_FIELD_W(u32, self, 0x6c, p[1]);
    DS_FIELD_W(u32, self, 0x70, p[2]);
    DS_FIELD_W(u32, self, 0x74, p[3]);
    u8 *cursor                   = (u8 *) (p + 4);
    for (s32 i = 0; i < 3; i++) {
        cursor = func_020bd940(self + 0x48 + 8 * i, cursor);
    }
    DS_VCALL(self, 0x00u, void (*)(ds_ptr), self);
    return cursor;
}
