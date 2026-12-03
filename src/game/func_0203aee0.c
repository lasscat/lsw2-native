/* Converted from lsw2-cpp (func_0203aee0) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

// Partial interface: unknown virtuals retain their observed vtable slots.
// Declarations only: the original vtable remains in the ROM data.
/* Lowered decl-only C++ vtable class Entity to DS_VCALL */

void func_0203aee0(ds_ptr self) {
    u8 *p = *(u8 **) (self + 0x10);
    u8 *q = p;
    if (q) {
        q -= 4;
    }
    if (q != 0) {
        u8 *r = p;
        if (r) {
            r -= 4;
        }
        if (DS_FIELD_R(u16, r, 0x5ce) & 1) {
            return;
        }
    }
    if (DS_FIELD_R(u8, self, 0xd) != 1) {
        return;
    }
    DS_FIELD_W(u8, self, 0xd, 2);
    DS_FIELD_R(ds_ptr, self, 0x4)->action(0x4a, 0, 1, 0);
    DS_FIELD_W(u32, DS_FIELD_R(ds_ptr, self, 0x4), 0x194, 0);
    DS_FIELD_W(u32, DS_FIELD_R(ds_ptr, self, 0x4), 0x64, 0);
}
