/* Converted from lsw2-cpp (func_0204a590) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x0204a590 (44 bytes).
 * Names and types are inferred from the binary.
 */
u8 func_0204a590(ds_ptr arg0, ds_ptr arg1_va) {
    u16 *arg1 = (arg1_va != 0u) ? DS_PTR(u16, arg1_va) : NULL;
    volatile u16 sp0;
    u8 temp_r2;
    u16 temp_r2_2;

    temp_r2 = DS_FIELD_R(u8, arg0, 0xD);
    if (temp_r2 != 0) {
        temp_r2_2 = DS_FIELD_R(u16, arg0, 0xE);
        *arg1     = temp_r2_2;
        sp0       = temp_r2_2;
    }
    return DS_FIELD_R(u8, arg0, 0xD);
}
