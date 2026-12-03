/* Converted from lsw2-cpp (func_020abe14) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

// Partial interface: only the observed vtable slot is declared.
// Declarations only: the original vtable remains in the ROM data.
/* Lowered decl-only C++ vtable class ObjABE14 to DS_VCALL */

void func_020abe14(ds_ptr arg0, ds_ptr arg1, s32 arg2) {
    s32 p = 0;

    if (func_0201c9e8((void *) arg2) != 0) {
        p = func_020abf08(arg0, arg2);
    }
    if (p != 0) {
        func_020abda4(p, 1);
        return;
    }
    p = func_0205e80c(0x20, 0, 4);
    if (p != 0) {
        p = (s32) func_020abc9c((void *) p, arg1, arg2);
    }
    DS_VCALL(arg0, 0x08u, void (*)(ds_ptr, ds_ptr), arg0, (void *) p);
    func_020abda4(p, 0);
}
