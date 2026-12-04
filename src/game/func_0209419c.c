/* Converted from lsw2-cpp (func_0209419c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x0209419c (32 bytes).
 * Names and types are inferred from the binary.
 */

void func_0209419c(ds_ptr arg0) {
    s32 temp_r1;

    temp_r1                  = DS_FIELD_R(u8, arg0, 9) - 1;
    DS_FIELD_W(u8, arg0, 9, (u8) temp_r1);
    if (temp_r1 & 0xFF) {
        return;
    }
    func_020940c4(arg0);
}
