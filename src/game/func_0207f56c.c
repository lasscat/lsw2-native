/* Converted from lsw2-cpp (func_0207f56c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

// The dispatched virtual lives in a second base sub-object at offset 0x08,
// so the call uses the adjusted "this" (obj + 8) and that base's vtable.
// Declarations only: the original vtables remain in the ROM data.

void func_0207f56c(ds_ptr obj_va, ds_ptr arg) {
    ds_ptr base = (u32)obj_va + 8;
    ds_ptr vtable = DS_FIELD_R(ds_ptr, base, 0);
    DS_ICALL(DS_FIELD_R(ds_ptr, vtable, 8), void (*)(ds_ptr, ds_ptr), base, arg);
}
