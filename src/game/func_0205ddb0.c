/* Converted from lsw2-cpp (func_0205ddb0) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

// Partial interface: unknown virtuals retain their observed vtable slots.
// Declarations only: the original vtable remains in the ROM data.
// Slot 0x1c takes the argument and a constant 0 and returns the next value.
/* Lowered decl-only C++ vtable class Actor5D to DS_VCALL */

s32 func_0205ddb0(ds_ptr obj, s32 arg) {
    u16 count = 0;
    while (arg != 0) {
        count = count + 1;
        // The original steps the argument back and forward by one 4-byte unit
        // around the call, each step guarded by its own null test.
        if (arg != 0) {
            arg -= 4;
        }
        if (arg != 0) {
            arg += 4;
        }
        arg = DS_VCALL(obj, 0x1cu, s32 (*)(ds_ptr, s32, s32), obj, arg, 0);
    }
    return count;
}
