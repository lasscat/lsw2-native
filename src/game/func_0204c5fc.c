/* Converted from lsw2-cpp (func_0204c5fc) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x0204c5fc (88 bytes).
 * Names and types are inferred from the binary.
 */

ds_ptr func_0204c5fc(ds_ptr arg0, s32 arg1, s32 arg2) {
    s16 sp[3];
    s32 sp8[0x12];
    s32 *var_r2;

    var_r2 = arg0;
    do {
        *var_r2++ = 0;
    } while ((u32) var_r2 < (u32) (arg0 + 6));
    sp[0] = 0;
    sp[1] = 0;
    sp[2] = 0;
    func_020accac(sp8, arg1, sp, arg2);
    func_0204c654(arg0, sp8);
    return arg0;
}
