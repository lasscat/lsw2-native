/* Converted from lsw2-cpp (func_020575ec) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x020575ec (132 bytes).
 * Names and types are inferred from the binary.
 *
 * The value of each axis is stored twice before the call that consumes it:
 * once into the slot that is read back after the call (sp8/sp4/sp0) and once
 * into a slot that is never read again (sp14/sp10/spC).  The write-only slots
 * are modelled as volatile locals so the compiler keeps them, the same
 * technique used by the already matched siblings func_02057788 / func_020577e0.
 */

typedef struct {
    s16 x;
    s16 y;
    s16 z;
    u8 flag;} Ang;

void func_020575ec(s32 arg0, ds_ptr arg1_va) {
    Ang *arg1 = (arg1_va != 0u) ? DS_PTR(Ang, arg1_va) : NULL;
    volatile s32 sp14;
    volatile s32 sp10;
    volatile s32 spC;
    volatile s32 sp8;
    volatile s32 sp4;
    volatile s32 sp0;
    u8 flag;
    s32 temp_r0;
    s32 temp_r0_2;
    s32 temp_r0_3;

    flag                                    = arg1->flag;
    DS_FIELD_W(u8, func_020aaeb4(), 0x242, flag);
    if (arg1->flag == 0) {
        return;
    }
    temp_r0                                  = arg1->z << 12;
    sp8                                      = temp_r0;
    sp14                                     = temp_r0;
    DS_FIELD_W(s32, func_020aaeb4(), 0x244, sp8);
    temp_r0_2                                = arg1->y << 12;
    sp4                                      = temp_r0_2;
    sp10                                     = temp_r0_2;
    DS_FIELD_W(s32, func_020aaeb4(), 0x248, sp4);
    temp_r0_3                                = arg1->x << 12;
    sp0                                      = temp_r0_3;
    spC                                      = temp_r0_3;
    DS_FIELD_W(s32, func_020aaeb4(), 0x24c, sp0);
}
