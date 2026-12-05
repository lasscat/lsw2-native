/* Converted from lsw2-cpp (func_020af718) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

// Partial interface: unknown virtuals retain their observed vtable slots.
// Declarations only: the original vtable remains in the ROM data.
//
// OwnerIndex: ROM vtable 0x02100668 (address point), slot 0x00 is this
// function (it takes an index and returns a pointer).
/* Lowered decl-only C++ vtable class OwnerIndex to DS_VCALL */

// A different hierarchy; only slot 0x2c is observed from this function.
/* Lowered decl-only C++ vtable class OwnerGlobal to DS_VCALL */

ds_ptr func_020af718(ds_ptr self, s32 n) {
    s16 count = 0;
    s16 i;
    s32 found = 0;
    if (n == 0) {
        return (u32) n * 0x70u + self + 0x240u;
    }
    if (n < 0) {
        ds_ptr g = DS_GLOBAL(ds_ptr, data_0210b348);
        s32 idx = (s16) DS_VCALL(g, 0x2cu, s32 (*)(ds_ptr), g);
        return (u32) idx * 0x70u + self + 0x240u;
    }
    for (i = 0; i < 4; i++) {
        u16 bits = DS_FIELD_R(u16, DS_VCALL(self, 0x00u, ds_ptr (*)(ds_ptr, s32), self, 0), 0x66);
        if (bits & (1 << (u16) i)) {
            count = count + 1;
        }
        if (count == n + 1) {
            found = i;
            break;
        }
    }
    ds_ptr result = (i == 4) ? (self + 0x440u)
                             : ((u32) found * 0x70u + self + 0x240u);
    return result;
}
