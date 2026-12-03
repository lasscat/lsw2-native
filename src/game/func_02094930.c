/* Converted from lsw2-cpp (func_02094930) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

// Partial interface: unknown virtuals retain their observed vtable slots.
// Declarations only: the original vtable remains in the ROM data.
// The polymorphic member of the owner object lives at owner + 0x70.
/* Lowered decl-only C++ vtable class Sub70 to DS_VCALL */

void func_02094930(ds_ptr self, ds_ptr a1, u32 a2, ds_ptr cmd) {
    u8 *sub = self + 0x70;
    if (DS_FIELD_R(u8, cmd, 0x3) == 1) {
        func_020949b8(self, a1, DS_FIELD_R(u8, cmd, 0x4), 1);
        return;
    }
    if (DS_FIELD_R(u8, cmd, 0x2) == 0) {
        u8 *obj = func_0205e80c(0x14, 3, 4);
        if (obj != 0) {
            obj = func_0209435c(obj, a1, a2, cmd);
        }
        ((ds_ptr) sub)->unknown08(obj);
    } else {
        func_02095bd0(self, a1, cmd);
    }
}
