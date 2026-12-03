/* Converted from lsw2-cpp (func_020863e4) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x020863e4 (72 bytes).
 * Names and types are inferred from the binary.
 */
void func_020863e4(s32 arg0) {
    ds_ptr p;
    u8 var_r6;

    p      = DS_ADDR(data_020f6ba8);
    var_r6 = 0;
    do {
        if (DS_FIELD_R(u16, p + (var_r6 * 0x24), 0x20) == 0) {
            func_02086600(arg0, var_r6);
        }
        var_r6 += 1;
    } while ((u32) var_r6 < 0x28U);
}
