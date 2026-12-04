/* Converted from lsw2-cpp (func_02029324) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x02029324 (40 bytes).
 * Names and types are inferred from the binary.
 */
void func_02029324(ds_ptr destination_va, s32 arg1, s32 arg2, s32 arg3) {
    DS_UNUSED(arg3);
    if (arg2 == 0) {
        DS_FIELD_W(s32, destination_va, 0, 0x7fffffff);
        return;
    }
    func_0202928c(destination_va, (ds_ptr) arg1, (ds_ptr) ((u32) arg2 + 0xb0u));
}
