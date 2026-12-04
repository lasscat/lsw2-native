/* Converted from lsw2-cpp (func_020adf4c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x020adf4c (40 bytes).
 * Names and types are inferred from the binary.
 */
void func_020adf4c(ds_ptr arg0) {
    u16 temp_r0 = DS_FIELD_R(u16, arg0, 2);

    if (temp_r0 != 0) {
        func_020ad8b4(temp_r0);
    } else {
        DS_FIELD_W(s32, DS_ADDR(data_0210b320), 0x48, 0x30);
    }
}
