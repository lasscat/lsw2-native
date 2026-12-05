/* Converted from lsw2-cpp (func_0200ce88) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

// Partial interface: unknown virtuals retain their observed vtable slots.
// Declarations only: the original vtable remains in the ROM data.
/* Lowered decl-only C++ vtable class Entity to DS_VCALL */

void func_0200ce88(ds_ptr self, ds_ptr arg1) {
    if (DS_FIELD_R(u8, self, 0x1c1) == 0) {
        func_0200cc40(self, arg1);
        return;
    }
    ds_ptr obj = DS_FIELD_R(ds_ptr, arg1, 0u);
    u16 state   = DS_FIELD_R(u16, obj, 0xc);
    // The state 1 and state 2 paths both dispatch slot 0x2c. The state 1 path
    // is the else arm of the first test, which is how the original block
    // layout puts it after the state 2 path.
    if (state != 1) {
        if (state == 2) {
            DS_VCALL(obj, 0x2cu, void (*)(ds_ptr, ds_ptr, s32, s32), obj, self, 2, 9);
        }
    } else {
        DS_VCALL(obj, 0x2cu, void (*)(ds_ptr, ds_ptr, s32, s32), obj, self, 2, 9);
    }
}
