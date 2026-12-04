/* Converted from lsw2-cpp (func_0208afb0) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x0208afb0 (40 bytes).
 * Names and types are inferred from the binary.
 */

void func_0208afb0(s32 arg0, ds_ptr arg1_va, s32 arg2, s32 arg3) {
    u8 *arg1 = (arg1_va != 0u) ? DS_PTR(u8, arg1_va) : NULL;
    if (*arg1 == (u8) arg2) {
        return;
    }
    func_0208afd8(arg0, arg1_va, arg2, arg3);
    *arg1 = arg2;
}
