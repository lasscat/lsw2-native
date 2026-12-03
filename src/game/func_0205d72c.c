/* Converted from lsw2-cpp (func_0205d72c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

// The vtable of this class lives in the ROM data; only its address point is
// referenced here (data_020fe614 = slot 0x00 = func_0205d39c).
// Partial interface: unknown virtuals retain their observed vtable slots.
// Declarations only: the original vtable remains in the ROM data.
/* Lowered decl-only C++ vtable class Entity5D to DS_VCALL */

// The derived class whose vtable address point is DS_GLOBAL(s32, data_020fe5dc)
// (slot 0x00 = func_0205d72c, slot 0x18 = func_0205d7a4). It adds no virtual
// of its own: the base sub-object sits at offset 0x00.
class Entity5D72c : public Entity5D {};

// The vtable of the derived class lives in the ROM data.

ds_ptr func_0205d72c(ds_ptr obj) {
    DS_FIELD_W(ds_ptr, obj, 0, (void *) DS_ADDR(data_020fe5dc));
    obj->unknown18();
    func_0205df2c((void **) (obj + 0x14));
    func_0205d3f4(obj);
    return obj;
}
