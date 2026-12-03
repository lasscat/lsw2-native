/* Converted from lsw2-cpp (func_0205d764) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

// The vtable of this class lives in the ROM data; only its address point is
// referenced here (DS_GLOBAL(s32, data_020fe5dc) = slot 0x00 = func_0205d72c).
// Declarations only: the original vtable remains in the ROM data.
//
// This is the class whose vtable address point is DS_GLOBAL(s32, data_020fe5dc)
// (slots 0x00..0x2c); only the slots actually dispatched are named.
/* Lowered decl-only C++ vtable class Entity764 to DS_VCALL */

ds_ptr func_0205d764(ds_ptr obj) {
    DS_FIELD_W(ds_ptr, obj, 0, (void *) DS_ADDR(data_020fe5dc));
    DS_VCALL(obj, 0x18u, void (*)(ds_ptr), obj);
    func_0205df2c((void **) (obj + 0x14));
    func_0205d3f4(obj);
    func_0205e84c(obj);
    return obj;
}
