/* Converted from lsw2-cpp (func_020569d8) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

// Partial interface: unknown virtuals retain their observed vtable slots.
// Declarations only: the original vtable remains in the ROM data.
/* Lowered decl-only C++ vtable class Entity to DS_VCALL */

void func_020569d8(s32 arg0, ds_ptr arg1) {
    ds_ptr obj = func_02067080(arg0, arg1[0], arg1[1]);
    if (obj == 0) {
        return;
    }
    DS_VCALL(obj, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), obj, arg1[2], 0, 1, 0);
    void *p = func_0205e80c(0x10, 0, 4);
    if (p == 0) {
        return;
    }
    func_020941bc(p, obj, 0, arg1[3], 1);
}
