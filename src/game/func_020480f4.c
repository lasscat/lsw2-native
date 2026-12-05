/* Converted from lsw2-cpp (func_020480f4) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

// Partial interface: unknown virtuals retain their observed vtable slots.
// Declarations only: the original vtable remains in the ROM data.
/* Lowered decl-only C++ vtable class Entity to DS_VCALL */

s32 func_020480f4(ds_ptr self, s32 type, ds_ptr arg2) {
    if (type == 7) {
        if (DS_FIELD_R(u16, arg2, 0xc) == 0x10) {
            u32 value = func_02062ae4(5) + 0x3cu;
            ds_ptr entity = DS_FIELD_R(ds_ptr, self, 0x4);
            u16 state = DS_FIELD_R(u16, entity + 0x100u, 0x82);
            if (value == state) {
                value = (value == 0x3cu) ? value + 1u : value - 1u;
            }
            DS_VCALL(entity, 0x24u, void (*)(ds_ptr, u32, u32, u32, u32),
                     entity, value, 1u, 1u, 0u);
            func_020190b4(arg2, DS_FIELD_R(ds_ptr, self, 0x4),
                          DS_FIELD_R(u8, self, 0xe) == 0 ? 0x28 : 0);
        }
        return 1;
    }
    return 0;
}
