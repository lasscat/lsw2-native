/* Converted from lsw2-cpp (func_0205d3c4) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

// The vtable of this class lives in the ROM data; only its address point is
// referenced here (DS_GLOBAL(s32, data_020fe614) = slot 0x00 = func_0205d39c).
// Declarations only: the original vtable remains in the ROM data.
/* Lowered decl-only C++ vtable class Entity5D to DS_VCALL */

// Teardown helper called on the object.

ds_ptr func_0205d3c4(ds_ptr obj) {
    DS_FIELD_W(ds_ptr, obj, 0, (void *) DS_ADDR(data_020fe614));
    DS_VCALL(obj, 0x18u, void (*)(ds_ptr), obj);
    func_0205e84c(obj);
    return obj;
}
