/* Converted from lsw2-cpp (func_02083cd8) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

// Partial interface: unknown virtuals retain their observed vtable slots.
// Declarations only: the original vtable remains in the ROM data.
/* Lowered decl-only C++ vtable class TileMap to DS_VCALL */

void func_02083cd8(ds_ptr map, ds_ptr target, s32 index, s32 offset) {
    s32 result = func_02083bdc(map, index, offset);
    if (result != 0) {
        DS_VCALL(target, 0x1cu, void (*)(ds_ptr, s32), target, result);
    }
}
