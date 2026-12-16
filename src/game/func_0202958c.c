/* Converted from lsw2-cpp (func_0202958c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

// Partial interface: unknown virtuals retain their observed vtable slots.
// Declarations only: the original vtable remains in the ROM data.
/* Lowered decl-only C++ vtable class Entity to DS_VCALL */

void func_0202958c(ds_ptr self, ds_ptr arg1) {
    ds_ptr e;
    func_0204a620(arg1 + 0x5ceu);
    game_input_update_record(arg1 + 0x5ceu, 0);
    e = DS_FIELD_R(ds_ptr, self, 0x88);
    if (e != 0u && !(DS_FIELD_R(u8, e, 0xc) & 2u)) {
        DS_VCALL(e, 0x0cu, void (*)(ds_ptr), e);
    }
    if (DS_FIELD_R(u8, arg1, 0x5d6) != 0) {
        return;
    }
    switch (DS_FIELD_R(u8, self, 0x8c)) {
        case 1:
            func_02029acc(self, arg1);
            break;
        case 2:
            func_02029f34(self, arg1);
            break;
        case 3:
        case 4:
            func_0202aa7c(self, arg1);
            break;
        case 5:
            func_0202abbc(self, arg1);
            break;
        case 6:
            func_0202abc8(self, arg1);
            break;
    }
}
