/* Converted from lsw2-cpp (func_0204c6b8) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x0204c6b8 (48 bytes).
 * Names and types are inferred from the binary.
 */

ds_ptr func_0204c6b8(ds_ptr arg0, ds_ptr arg1, ds_ptr arg2) {
    s32 *var_r3;

    var_r3 = arg0;
    do {
        *var_r3 = 0;
        var_r3 += 1;
    } while (var_r3 < arg0 + 6);
    func_0204c6e8(arg0, arg1);
    return arg0;
}
