/* Converted from lsw2-cpp (func_0206f748) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

// Partial interface: the manager object behind the global pointer
// DS_GLOBAL(ds_ptr, data_0210b348) is only used through its slot 0x3c virtual here.  The
// declaration matches the one already used for the same global in
// src/auto/func_020719e0.cpp.  Declarations only: the original vtable
// remains in the ROM data.
/* Lowered decl-only C++ vtable class GlobalManager to DS_VCALL */

#define PTR(base, off) ((void *) ((s8 *) (base) + (off)))

void func_0206f748(ds_ptr obj) {
    DS_GLOBAL(ds_ptr, data_0210b348)->unknown3c();

    func_0206574c(PTR(obj, 0x5c), 6, -2);
    func_02065600(PTR(obj, 0x5c), 4);

    s32 first = func_02065be8(PTR(obj, 0x5c), 1, 127, 12, func_02066708(102), 1);
    func_0206574c(PTR(obj, 0x5c), 0, -2);
    DS_FIELD_W(u32, obj, 0xa0, first);

    s32 second                  = func_02065be8(PTR(obj, 0x5c), first, 86, 152, func_02066708(105), 1);
    s32 third                   = func_02065be8(PTR(obj, 0x5c), second, 170, 152, func_02066708(138), 1);
    DS_FIELD_W(u32, obj, 0x98, third);

    func_02065600(PTR(obj, 0x5c), 3);
    func_0206574c(PTR(obj, 0x5c), 9, -2);
    func_02072900(652);
}
