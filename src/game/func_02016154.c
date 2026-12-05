/* Converted from lsw2-cpp (func_02016154) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

// Partial interface: unknown virtuals retain their observed vtable slots.
// Declarations only: the original vtable remains in the ROM data.
/* Lowered decl-only C++ vtable class Entity to DS_VCALL */

typedef void (*Entity_interact_fn)(ds_ptr self, ds_ptr obj, s32 a, s32 b);

void func_02016154(ds_ptr obj, ds_ptr arg) {
    ds_ptr entity;

    if (DS_FIELD_R(u8, obj, 0x1c0) == 0) {
        entity = DS_FIELD_R(ds_ptr, arg, 0);
        switch (DS_FIELD_R(u16, entity, 0xc)) {
            case 1:
                DS_FIELD_W(u8, obj, 0x1c0, 1);
                DS_FIELD_W(u8, obj, 0x214, 0x19);
                entity = DS_FIELD_R(ds_ptr, arg, 0);
                DS_VCALL(entity, 0x2c, Entity_interact_fn, entity, obj, 10, 0);
                break;
        }
    }
}
