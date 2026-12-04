/* Converted from lsw2-cpp (func_02012650) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

// Partial interface: unknown virtuals retain their observed vtable slots.
// Declarations only: the original vtable remains in the ROM data.
/* Lowered decl-only C++ vtable class Entity to DS_VCALL */

void func_02012650(ds_ptr obj, ds_ptr other) {
    u32 kind = DS_FIELD_R(u32, obj, 0x194);
    switch (kind) {
        case 0x800: {
            u8 state = DS_FIELD_R(u8, obj, 0x214);
            if (state != 0x11 && state != 3) {
                return;
            }
            u32 value = (u16) (DS_FIELD_R(u16, obj, 0x212) + 0xff20);
            if (value <= 1) {
                DS_VCALL(obj, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), obj, 0x35, 0, 1, 0);
            } else {
                DS_VCALL(obj, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), obj, 0, 1, 1, 0);
            }
            DS_FIELD_W(u8, obj, 0x214, 0x10);
            break;
        }
        case 0x200000:
            func_0201270c(obj);
            break;
    }
}
