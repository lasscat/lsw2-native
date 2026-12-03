/* Converted from lsw2-cpp (func_02056a44) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

// Partial interface: unknown virtuals retain their observed vtable slots.
// Declarations only: the original vtable remains in the ROM data.
/* Lowered decl-only C++ vtable class Entity to DS_VCALL */

void func_02056a44(s32 arg0, ds_ptr arg1) {
    ds_ptr obj = func_02067080(arg0, arg1[0], arg1[1]);
    if (obj == 0) {
        return;
    }
    DS_VCALL(obj, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), obj, arg1[2], arg1[3] != 0, 1, arg1[4] != 0);
    if (arg1[5] == 0) {
        return;
    }
    void *part = func_0205e80c(0x10, 0, 4);
    if (part == 0) {
        return;
    }
    func_020941bc(part, obj, 0, arg1[5], 1);
}
