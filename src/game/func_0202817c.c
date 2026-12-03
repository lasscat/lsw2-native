/* Converted from lsw2-cpp (func_0202817c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

// Partial interface: unknown virtuals retain their observed vtable slots.
// Declarations only: the original vtable remains in the ROM data.
/* Lowered decl-only C++ vtable class Entity to DS_VCALL */

void func_0202817c(ds_ptr a, ds_ptr b) {
    if (a == 0 || b == 0) {
        return;
    }
    func_02029428(b);
    DS_VCALL(b, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), b, 0x29, 0, 1, 0);
    DS_VCALL(a, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), a, 0xf, 0, 1, 0);
}
