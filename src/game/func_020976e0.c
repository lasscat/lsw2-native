/* Converted from lsw2-cpp (func_020976e0) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

// Partial interface: unknown virtuals retain their observed vtable slots.
// Declarations only: the original vtable remains in the ROM data.
/* Lowered decl-only C++ vtable class Actor976E0 to DS_VCALL */

s32 func_020976e0(ds_ptr self, ds_ptr arg) {
    if (DS_FIELD_R(u8, self, 0x3a) != 0) {
        return 0;
    }
    if (DS_FIELD_R(u8, self, 0x2d) == 1 || DS_FIELD_R(u8, self, 0x2d) == 4) {
        if (game_input_is_just_pressed(DS_ADDR(data_021027f8), 1, 4) == 0 || DS_FIELD_R(u8, arg, 0x5d6) != 0) {
            return 0;
        }
    }
    if (DS_FIELD_R(u8, self, 0x2d) == 4) {
        if (func_020111b0(arg, 0x2000000) == 0) {
            return 0;
        }
    }
    if (DS_FIELD_R(u8, self, 0x38) == 0 || DS_FIELD_R(u8, self, 0x2c) != 0 || DS_FIELD_R(u8, self, 0x2d) == 1 ||
        (DS_FIELD_R(u8, self, 0x2d) == 4 && func_020111b0(arg, 0x2000000) != 0)) {
        s32 limit = DS_FIELD_R(u32, DS_ADDR(data_02108d90), 0x4c8);
        if (limit >= (s32) (DS_FIELD_R(u32, self, 0x34) + DS_FIELD_R(u32, self, 0x30))) {
            DS_FIELD_W(u32, self, 0x34, limit);
            DS_VCALL(self, 0x10u, void (*)(ds_ptr, ds_ptr), self, arg);
            DS_FIELD_W(u8, self, 0x38, 1);
            if (DS_FIELD_R(u8, self, 0x39) == 0) {
                DS_FIELD_W(u8, self, 0x3a, 1);
                return 1;
            }
        }
    }
    return 0;
}
