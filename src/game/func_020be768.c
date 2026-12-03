/* Converted from lsw2-cpp (func_020be768) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x020be768 (48 bytes).
 * Names and types are inferred from the binary.
 */
void func_020be768(s32 arg0, ds_ptr arg1) {
    volatile s32 sp0;
    volatile s32 sp4;
    s32 temp_r0;
    temp_r0                      = DS_FIELD_R(s32, arg1, 0x6C) + (DS_ADDR(data_0210e1f8))[DS_FIELD_R(s32, arg1, 0x4C)];
    sp0                          = temp_r0;
    sp4                          = temp_r0;
    DS_FIELD_W(s32, arg1, 0x6C, temp_r0);
}
