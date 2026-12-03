/* Converted from lsw2-cpp (func_020abeac) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

// Partial interface: unknown virtuals retain their observed vtable slots.
// Declarations only: the original vtable remains in the ROM data.
/* Lowered decl-only C++ vtable class CABEACObject to DS_VCALL */

s32 func_020abeac(ds_ptr self, ds_ptr other) {
    if (other != 0) {
        if (func_020abdc0(other) != 0) {
            DS_VCALL(self, 0x0cu, void (*)(ds_ptr, ds_ptr), self, other);
            if (other != 0) {
                func_020abd50(other);
                func_0205e84c(other);
            }
            return 1;
        }
    }
    return 0;
}
