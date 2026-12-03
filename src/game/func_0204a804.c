/* Converted from lsw2-cpp (func_0204a804) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

// Partial interface: unknown virtuals retain their observed vtable slots.
// Declarations only: the original vtable remains in the ROM data.
/* Lowered decl-only C++ vtable class Entity to DS_VCALL */

void func_0204a804(ds_ptr flags_va, ds_ptr ent) {
    u16 *flags = (flags_va != 0u) ? DS_PTR(u16, flags_va) : NULL;
    u16 fl    = *flags;
    u16 state = DS_FIELD_R(u16, ent + 0x182, 0);
    if (fl & 0xc0) {
        if (state == 6 || state == 0xb) {
            return;
        }
        DS_VCALL(ent, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), ent, 6, 1, 0, 0);
    } else {
        if ((fl & 0x30) && state != 1 && state != 0xa) {
            DS_VCALL(ent, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), ent, 1, 1, 0, 0);
        }
    }
}
