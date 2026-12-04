/* Converted from lsw2-cpp (func_0201c9e8) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x0201c9e8 (52 bytes).
 * Names and types are inferred from the binary.
 */
u32 func_0201c9e8(ds_ptr arg0) {
    u16 temp_r2;
    u32 var_r3;
    u32 var_ip;

    var_r3 = 0;
    var_ip = 0;
    do {
        temp_r2 = DS_FIELD_R(u16, arg0, ((u32)(var_ip + 1) << 1));
        var_ip += 1;
        if (temp_r2 != 0xFFFF) {
            var_r3 += 1;
        }
    } while (var_ip < 4U);
    return var_r3;
}
