/* Converted from lsw2-cpp (func_02024394) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x02024394 (56 bytes).
 * Names and types are inferred from the binary.
 */
void func_02024394(ds_ptr arg0, ds_ptr arg1) {
    ds_ptr temp_r2;

    temp_r2 = DS_FIELD_R(ds_ptr, arg1, 0x0);
    switch (DS_FIELD_R(u16, temp_r2, 0xC)) {
        case 1:
            if (!(DS_FIELD_R(u32, temp_r2, 0x1B8) & 0x02000000)) {
                return;
            }
            DS_FIELD_W(ds_ptr, arg0, 0x218, temp_r2);
            DS_FIELD_W(s32, arg0, 0x220, DS_FIELD_R(s32, arg0, 0x220) + 1);
            break;
        case 4:
            break;
    }
}
