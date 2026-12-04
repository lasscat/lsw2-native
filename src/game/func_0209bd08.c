/* Converted from lsw2-cpp (func_0209bd08) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_0209bd08(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    /* ARM memsets sp+0x0; a local handed to a DS callee as a ds_ptr must live
     * in the DS scratch stack, not the host stack. */
    ds_ptr sp0_va = ds_stack_alloc(24u);

    ds_memset(sp0_va, 0, (u32)(arg3 + 1));
    func_02066b4c(arg2, arg3, (arg1 * 0x18) + (arg0 + 0x51));
}
