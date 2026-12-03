/* Converted from lsw2-cpp (func_020207fc) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

// Partial interface: unknown virtuals retain their observed vtable slots.
// Declarations only: the original vtable remains in the ROM data.
/* Lowered decl-only C++ vtable class Entity to DS_VCALL */

// Raw view of the object header: the vptr lives at offset 0.
typedef struct EntityHeader {
    ds_ptr vptr;} EntityHeader;

// The class vtable of this entity type; it stays in the ROM data.

ds_ptr func_020207fc(ds_ptr obj) {
    func_02011384(obj);
    ((EntityHeader *) obj)->vptr = (void *) DS_ADDR(data_020fd5a0);
    DS_FIELD_W(u8, obj, 0x1bc, 0);
    DS_VCALL(obj, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), obj, 0x8a, 1, 1, 0);
    DS_FIELD_R(u32, obj, 0x8) &= ~0x1000000;
    return obj;
}
