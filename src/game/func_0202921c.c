/* Converted from lsw2-cpp (func_0202921c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x0202921c (64 bytes).
 * Names and types are inferred from the binary.
 */

void func_0202921c(ds_ptr arg0, u16 arg1) {
    if (arg0 == 0) {
        return;
    }
    func_0204a5f8(arg0 + 0x5ce, ds_host_to_va(&arg1));
    func_020291d4(arg0, 0x40);
}
