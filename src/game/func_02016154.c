/* Converted from lsw2-cpp (func_02016154) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

// Partial interface: unknown virtuals retain their observed vtable slots.
// Declarations only: the original vtable remains in the ROM data.
/* Lowered decl-only C++ vtable class Entity to DS_VCALL */

void func_02016154(ds_ptr obj, ds_ptr arg) {
    if (DS_FIELD_R(u8, obj, 0x1c0) == 0) {
        switch (DS_FIELD_R(u16, *arg, 0xc)) {
            case 1:
                DS_FIELD_W(u8, obj, 0x1c0, 1);
                DS_FIELD_W(u8, obj, 0x214, 0x19);
                (*arg)->interact(obj, 10, 0);
                break;
        }
    }
}
