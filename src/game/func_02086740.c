/* Converted from lsw2-cpp (func_02086740) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x02086740 (100 bytes).
 * Names and types are inferred from the binary.
 */

s32 func_02086740(s32 arg0, s32 arg1) {
    if (func_0208671c(arg0, arg1) == 0) {
        goto ret0;
    }
    if (arg1 <= 0) {
        if (arg1 != 0) {
            goto ret1;
        }
    } else if ((arg1 <= 0x10) && (arg1 >= 0xD)) {
        if ((arg1 != 0xD) && (arg1 != 0xE) && (arg1 != 0x10)) {
            goto ret1;
        }
    } else {
        goto ret1;
    }
    return game_save_has_flag(arg0, 0xA);
ret1:
    return 1;
ret0:
    return 0;
}
