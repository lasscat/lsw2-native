/* Converted from lsw2-cpp (func_0202c698) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

// Partial interface: only the observed vtable slots are declared.
// Declarations only: the original vtable remains in the ROM data.
/* Lowered decl-only C++ vtable class ActorState to DS_VCALL */

void func_0202c698(ds_ptr unused, ds_ptr obj, s32 flag) {
    if (flag != 0) {
        u8 f = DS_FIELD_R(u8, obj, 0xc);
        if (!(f & 4)) {
            DS_FIELD_W(u8, obj, 0xc, f | 2);
            DS_VCALL(obj, 0x08u, void (*)(ds_ptr), obj);
            DS_FIELD_R(u8, obj, 0xc) |= 4;
        } else {
            DS_FIELD_W(u8, obj, 0xc, f | 2);
            DS_VCALL(obj, 0x14u, void (*)(ds_ptr), obj);
        }
    } else {
        DS_FIELD_R(u8, obj, 0xc) &= ~2;
        DS_VCALL(obj, 0x10u, void (*)(ds_ptr), obj);
    }
}
