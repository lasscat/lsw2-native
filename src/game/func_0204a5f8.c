/* Converted from lsw2-cpp (func_0204a5f8) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x0204a5f8 (40 bytes).
 * Names and types are inferred from the binary.
 */
void func_0204a5f8(ds_ptr arg0, ds_ptr arg1_va) {
    u16 *arg1 = (arg1_va != 0u) ? DS_PTR(u16, arg1_va) : NULL;
    volatile u16 sp0;
    u16 temp_r1;

    DS_FIELD_W(s8, arg0, 0xD, 1);
    temp_r1                     = *arg1;
    sp0                         = temp_r1;
    DS_FIELD_W(u16, arg0, 0xE, temp_r1);
}
