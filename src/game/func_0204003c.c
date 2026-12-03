/* Converted from lsw2-cpp (func_0204003c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Lowered decl-only C++ vtable class Entity to DS_VCALL */

void func_0204003c(ds_ptr arg0, ds_ptr arg1) {
    if (arg1 != 0 && (DS_FIELD_R(u16, arg1, 0xc) & 3) != 0) {
        DS_VCALL(arg1, 0x2cu, void (*)(ds_ptr, ds_ptr, s32, s32), arg1, arg0, 1, 0);
    }
}
