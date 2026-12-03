/* Converted from lsw2-cpp (func_020248f0) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

// Partial interface: unknown virtuals retain their observed vtable slots.
// Declarations only: the original vtable remains in the ROM data.
/* Lowered decl-only C++ vtable class Entity to DS_VCALL */

void func_020248f0(ds_ptr obj, s32 arg) {
    if (DS_FIELD_R(u16, obj, 0x212) == 0xa4) {
        if (arg == 6 ||
            arg == 6) { // FAKE: duplicated compare leaves a late-folded join that keeps the block-1 receiver copy (mov r0,r4)
            DS_FIELD_W(u8, obj, 0x1bc, arg);
            DS_VCALL(obj, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), obj, 0x35, 0, 1, 0);
        }
        return;
    }
    if (arg != 6) {
        return;
    }
    DS_FIELD_W(u8, obj, 0x1bc, arg);
    if (DS_FIELD_R(u16, obj, 0x212) == 0x2b) {
        DS_VCALL(obj, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), obj, 0x58, 0, 1, 0);
    } else {
        DS_VCALL(obj, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), obj, 0x56, 0, 1, 0);
    }
    func_0209f9d8(obj + 0xd4);
}
