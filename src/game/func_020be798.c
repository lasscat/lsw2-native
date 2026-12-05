/* Converted from lsw2-cpp (func_020be798) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x020be798 (80 bytes).
 *
 * Adds a stride-4 table entry, scaled by the third argument, to the accumulator
 * at +0x6c. The smull/adds/adc/lsr/orr sequence computes:
 *     delta = ((s64) table[index] * factor + 0x800) >> 12
 */
void func_020be798(s32 arg0, ds_ptr arg1, s32 arg2) {
    volatile s32 sp0;
    volatile s32 sp4;
    s32 temp_r0;
    s32 index = DS_FIELD_R(s32, arg1, 0x4C);
    /* ARM: ldr r3,[table, index, lsl #2] at DS address 0x0210e1f8. */
    s32 val   = DS_FIELD_R(s32, DS_ADDR(data_0210e1f8), (u32)index << 2);
    s32 factor = *(volatile s32 *) &arg2; /* homed arg at [sp,#0x10] */
    s32 delta = (s32) (((s64) val * factor + 0x800) >> 12);
    s32 acc   = DS_FIELD_R(s32, arg1, 0x6C);
    temp_r0 = acc + delta;
    sp0 = temp_r0;
    sp4 = temp_r0;
    (void)sp0; /* the two ARM stores to [sp,#0]/[sp,#4] are dead stack slots */
    (void)sp4;
    DS_FIELD_W(s32, arg1, 0x6C, temp_r0);
}
