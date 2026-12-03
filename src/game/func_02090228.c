/* Converted from lsw2-cpp (func_02090228) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x02090228 (120 bytes).
 * Names and types are inferred from the binary.
 */
void func_02090228(ds_ptr arg0) {
    void **var_ip;
    void *temp_r2;
    u32 var_r3;

    for (var_r3 = 0; var_r3 < (u32) DS_FIELD_R(u32, arg0, 0x3C8); var_r3++) {
        var_ip  = (void **) (arg0 + var_r3 * 0x24);
        temp_r2 = *var_ip;
        if (DS_FIELD_R(s32, arg0, 0x3CC) & (1 << var_r3)) {
            DS_FIELD_R(s32, temp_r2, 8) |= 1;
        } else {
            DS_FIELD_R(s32, temp_r2, 8) &= ~1;
        }
    }
    func_020902a0(arg0, DS_ADDR(data_021019f4), 1);
    func_020902a0(arg0, (void **) (arg0 + 0x390), 0);
}
