/* Converted from lsw2-cpp (func_0201c6c8) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

// Partial interface: unknown virtuals retain their observed vtable slots.
// Declarations only: the original vtable remains in the ROM data.
//
// The class is kept distinct from the pilot's "Entity": the slot 0x2c call
// observed here passes only one argument (r0 = this, r1 = value, method
// address in r2), while the pilot's slot 0x2c call passes four words
// (r0 = this, r1 = Entity *, r2, r3, method address in ip).
/* Lowered decl-only C++ vtable class Entity2 to DS_VCALL */

void func_0201c6c8(ds_ptr obj) {
    if (DS_FIELD_R(u8, obj, 0xa4) == 0) {
        return;
    }
    // Class-pointer field: word at +0x80 is a DS address (ldr r0, [r4, #0x80]).
    ds_ptr other = DS_FIELD_R(ds_ptr, obj, 0x80);
    int res        = DS_VCALL(other, 0x08u, s32 (*)(ds_ptr, ds_ptr, s32, s32), other, obj, DS_FIELD_R(s32, obj, 0x8c), DS_FIELD_R(s32, obj, 0x90));
    u8 prev        = DS_FIELD_R(u8, obj, 0xa5);
    if (res != prev) {
        DS_FIELD_W(u8, obj, 0xa5, res);
        DS_VCALL(obj, 0x2cu, void (*)(ds_ptr, s32), obj, res);
    }
}
