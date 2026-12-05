/* Converted from lsw2-cpp (func_02076c50) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x02076c50 (96 bytes).
 * Names and types are inferred from the binary.
 */
void func_02076c50(s32 arg0, s32 arg1) {
    s32 temp_r0;
    ds_ptr temp_r2;
    ds_ptr var_r3;

    var_r3 = DS_FIELD_R(ds_ptr, ((u32) DS_ADDR(data_021019f4) + (u32) DS_GLOBAL(s32, data_027e02a4) * (u32) 0x38), 4);
    if (var_r3 == 0) {
        return;
    }
    do {
        temp_r2 = DS_FIELD_R(ds_ptr, var_r3, 0);
        if (DS_FIELD_R(u16, temp_r2, 0xC) & 7) {
            temp_r0 = DS_FIELD_R(s32, temp_r2, 8);
            if (arg1 != 0) {
                DS_FIELD_W(s32, temp_r2, 8, (s32) (temp_r0 | 1));
            } else {
                DS_FIELD_W(s32, temp_r2, 8, (s32) (temp_r0 & ~1));
            }
        }
        var_r3 = DS_FIELD_R(ds_ptr, var_r3, 4);
    } while (var_r3 != 0);
}
