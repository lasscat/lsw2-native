/* Converted from lsw2-cpp (func_0202adf8) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x0202adf8 (60 bytes).
 * Names and types are inferred from the binary.
 */

s32 func_0202adf8(ds_ptr arg0, s32 arg1) {
    if (DS_FIELD_R(u8, arg0, 0x90) != 0) {
        return 0;
    }
    if (func_020272f4(arg0, arg1) == 0) {
        return 1;
    }
    DS_FIELD_W(s8, arg0, 0x91, 0);
    return func_020272cc(arg0);
}
