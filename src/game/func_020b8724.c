/* Converted from lsw2-cpp (func_020b8724) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x020b8724 (76 bytes).
 * Names and types are inferred from the binary.
 */
void func_020b8724(void) {
    s32 var_r6;
    ds_ptr var_r7;

    var_r7 = DS_ADDR(data_0210dc2f);
    var_r6 = 0xF;
    do {
        ds_ptr p = DS_GLOBAL(ds_ptr, data_0210daf0);
        u8 b = DS_FIELD_R(u8, var_r7, 4);
        if (DS_FIELD_R(u8, p, 0x39) == b) {
            func_020b7f90((u8) var_r6, 0);
        }
        var_r7 = (ds_ptr)((u32)var_r7 - 1u);
        var_r6 -= 1;
    } while (var_r6 >= 0);
}
