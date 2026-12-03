/* Converted from lsw2-cpp (func_02059c04) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

// Partial interface: unknown virtuals retain their observed vtable slots.
// Declarations only: the original vtable remains in the ROM data.
/* Lowered decl-only C++ vtable class Entity to DS_VCALL */

void func_02059c04(ds_ptr self, ds_ptr event) {
    ds_ptr obj = func_02067080(self, DS_FIELD_R(u8, event, 0x0), DS_FIELD_R(u8, event, 0x1));
    if (obj == 0) {
        return;
    }
    if (DS_FIELD_R(u16, obj, 0xc) != 4) {
        return;
    }
    if (func_02086e4c(DS_ADDR(data_02104d90), DS_FIELD_R(u8, event, 0x2)) == 0) {
        return;
    }
    DS_VCALL(obj, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), obj, 0x56, 0, 1, 0);
}
