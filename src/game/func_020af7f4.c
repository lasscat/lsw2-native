/* Converted from lsw2-cpp (func_020af7f4) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

// Partial interface: unknown virtuals retain their observed vtable slots.
// Declarations only: the original vtable stays in the ROM data.
//
// OwnerAF7F4: ROM vtable 0x02100668 (address point), 10 slots (0x00..0x24).
//   slot 0x00 -> takes an index, returns a pointer to another object
//   slot 0x04 -> returns a pointer to another object of the same hierarchy
/* Lowered decl-only C++ vtable class OwnerAF7F4 to DS_VCALL */

// A different hierarchy; only slot 0x2c is observed from this function.
/* Lowered decl-only C++ vtable class OwnerGlobal to DS_VCALL */

u8 func_020af7f4(ds_ptr self) {
    int n    = DS_GLOBAL(ds_ptr, data_0210b348)->unknown2c();
    u8 count = 0;
    u16 bits = DS_FIELD_R(u16, DS_VCALL(self, 0x00u, ds_ptr (*)(ds_ptr, s32), self, 0), 0x66);
    for (s32 i = 0; i < n; i++) {
        if (bits & (1 << i)) {
            count++;
        }
    }
    return count;
}
