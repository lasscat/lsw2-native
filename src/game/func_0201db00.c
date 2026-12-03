/* Converted from lsw2-cpp (func_0201db00) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

// Partial interface: unknown virtuals retain their observed vtable slots.
// Declarations only: the original vtable remains in the ROM data.
/* Lowered decl-only C++ vtable class Entity to DS_VCALL */

void func_0201db00(ds_ptr obj, ds_ptr arg_va) {
    ds_ptr *arg = (arg_va != 0u) ? DS_PTR(ds_ptr, arg_va) : NULL;
    ds_ptr other = *arg;
    switch (DS_FIELD_R(u16, other, 0xc)) {
        case 1:
            if (DS_FIELD_R(u8, obj, 0x216) == 0) {
                DS_VCALL(other, 0x2cu, void (*)(ds_ptr, ds_ptr, s32, s32), other, obj, 0, 0);
                DS_FIELD_W(u8, obj, 0x1bc, 1);
            }
            break;
        case 4:
            break;
    }
}
