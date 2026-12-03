/* Converted from lsw2-cpp (func_020594cc) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x020594cc (56 bytes).
 * Names and types are inferred from the binary.
 */
void func_020594cc(s32 arg0, ds_ptr arg1_va) {
    u8 *arg1 = (arg1_va != 0u) ? DS_PTR(u8, arg1_va) : NULL;
    if (*arg1 != 0) {
        DS_GLOBAL(s32, data_02104d90) &= ~4;
        DS_GLOBAL(s32, data_02104d90) |= 4;
        return;
    }
    DS_GLOBAL(s32, data_02104d90) &= ~4;
}
