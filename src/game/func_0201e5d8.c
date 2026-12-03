/* Converted from lsw2-cpp (func_0201e5d8) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

// Partial interface: unknown virtuals retain their observed vtable slots.
// Declarations only: the original vtable remains in the ROM data.
// Same hierarchy as the pilot class (slot 0x2c has the pilot's
// interact(Entity *, int, int) shape) but with the extra slots 0x30..0x40
// that this function dispatches through, so it is named separately here.
/* Lowered decl-only C++ vtable class Entity40 to DS_VCALL */

void func_0201e5d8(ds_ptr obj, ds_ptr arg_va) {
    ds_ptr *arg = (arg_va != 0u) ? DS_PTR(ds_ptr, arg_va) : NULL;
    ds_ptr other = *arg;
    switch (DS_FIELD_R(u16, other, 0xc)) {
        case 1:
            if (DS_FIELD_R(u8, obj, 0x216) != 0) {
                DS_VCALL(other, 0x40u, void (*)(ds_ptr, s32), other, 0);
            }
            break;
        case 4:
            if (DS_FIELD_R(u16, obj, 0x212) == 0x86) {
                DS_VCALL(other, 0x2cu, void (*)(ds_ptr, ds_ptr, s32, s32), other, obj, 10, 0);
            } else if (DS_FIELD_R(u8, obj, 0x216) == 0 && DS_FIELD_R(u16, other, 0x212) == 0x9b) {
                DS_VCALL(other, 0x2cu, void (*)(ds_ptr, ds_ptr, s32, s32), other, obj, 10, 0);
            }
            break;
    }
}
