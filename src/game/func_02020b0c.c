/* Converted from lsw2-cpp (func_02020b0c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

// Partial interface: unknown virtuals retain their observed vtable slots.
// Declarations only: the original vtable remains in the ROM data.
/* Lowered decl-only C++ vtable class Entity to DS_VCALL */

void func_02020b0c(ds_ptr obj, s32 arg) {
    if (arg != 3) {
        return;
    }
    if (DS_FIELD_R(u16, obj, 0x212) != 0x143) {
        DS_FIELD_W(u8, obj, 0x1bc, arg);
        return;
    }
    DS_VCALL(obj, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), obj, 0x58, 0, 1, 0);
    DS_FIELD_W(u8, obj, 0x1bc, 2);
}
