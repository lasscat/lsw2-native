/* Converted from lsw2-cpp (func_02057788) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x02057788 (88 bytes).
 * Names and types are inferred from the binary.
 */

void func_02057788(s32 arg0, ds_ptr arg1) {
    volatile s32 spC;
    volatile s32 sp8;
    volatile s32 sp4;
    volatile s32 sp0;
    s32 temp_r0;
    s32 temp_r0_2;

    DS_FIELD_W(s8, func_020aaeb4(), 0x2D4, 1);
    temp_r0                                  = DS_FIELD_R(u8, arg1, 0) << 0xC;
    sp4                                      = temp_r0;
    spC                                      = temp_r0;
    DS_FIELD_W(s32, func_020aaeb4(), 0x2D8, sp4);
    temp_r0_2                                = DS_FIELD_R(u8, arg1, 1) << 0xC;
    sp0                                      = temp_r0_2;
    sp8                                      = temp_r0_2;
    DS_FIELD_W(s32, func_020aaeb4(), 0x2DC, sp0);
}
