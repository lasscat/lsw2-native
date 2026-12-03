/* Converted from lsw2-cpp (func_0205ab6c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x0205ab6c (44 bytes).
 * arg0 is a 16-bit index; 0xffff means "none" and skips the update.
 */

void func_0205ab6c(u32 arg0) {
    if (arg0 == 0xffff) {
        return;
    }
    func_0205b248(DS_GLOBAL(s32, data_021027f4), arg0);
}
