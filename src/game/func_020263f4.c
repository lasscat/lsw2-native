/* Converted from lsw2-cpp (func_020263f4) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

// Partial interface: unknown virtuals retain their observed vtable slots.
// Declarations only: the original vtable remains in the ROM data.
/* Lowered decl-only C++ vtable class Entity to DS_VCALL */

void func_020263f4(ds_ptr obj, s32 arg1) {
    switch (DS_FIELD_R(u16, obj, 0x212)) {
        case 0xbd:
        case 0xbe:
        case 0xbf:
        case 0xc0:
        case 0xc1:
        case 0xc2:
        case 0xc3:
        case 0xc4:
            if (arg1 == 1) {
                DS_VCALL(obj, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), obj, 0x8b, 1, 1, 0);
            }
            break;
        default:
            func_02016c38(obj, arg1);
    }
}
