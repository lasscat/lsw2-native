/* Converted from lsw2-cpp (func_02021e6c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

// Partial interface: unknown virtuals retain their observed vtable slots.
// Declarations only: the original vtable remains in the ROM data.
/* Lowered decl-only C++ vtable class Entity to DS_VCALL */

void func_02021e6c(ds_ptr obj) {
    switch (DS_FIELD_R(u8, obj, 0x1bc)) {
        case 0: {
            u16 v = DS_FIELD_R(u16, obj, 0x212);
            if (v == 0x81) {
                DS_VCALL(obj, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), obj, 0x56, 0, 1, 0);
            } else if (v == 0x82) {
                DS_VCALL(obj, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), obj, 0x56, 0, 1, 0);
            } else {
                DS_VCALL(obj, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), obj, 0x5a, 0, 1, 0);
            }
            DS_FIELD_W(u8, obj, 0x1bc, 1);
            break;
        }
        case 1:
            break;
        case 2: {
            u16 v = DS_FIELD_R(u16, obj, 0x212);
            if (v == 0x81) {
                DS_VCALL(obj, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), obj, 0x5a, 0, 1, 0);
                DS_FIELD_W(u8, obj, 0x1bc, 3);
            }
            break;
        }
        case 3:
            break;
        case 4:
            break;
    }
}
