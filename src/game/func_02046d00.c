/* Converted from lsw2-cpp (func_02046d00) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

// Partial interface: unknown virtuals retain their observed vtable slots.
// Declarations only: the original vtable remains in the ROM data.
/* Lowered decl-only C++ vtable class Entity to DS_VCALL */

typedef void (*VoidIntFn)(void *, s32);

void func_02046d00(ds_ptr self, u8 arg1) {
    if (arg1 == 0x1f) {
        return;
    }
    DS_FIELD_W(u8, self, 0x16, arg1);
    DS_FIELD_W(u8, self, 0x1a, 0);
    u8 idx                      = DS_FIELD_R(u8, self, 0x16);
    u8 value                    = *((u8 *) (DS_ADDR(data_020ed2e9) + (idx * 0x10)));
    if (value != 0xf5) {
        DS_FIELD_R(ds_ptr, self, 0x4)->action(value, 0, 1, 0);
    }
    idx          = DS_FIELD_R(u8, self, 0x16);
    VoidIntFn fn = *(VoidIntFn *) (DS_ADDR(data_020ed2ec) + (idx * 0x10));
    if (fn == 0) {
        return;
    }
    fn(self, 1);
}
