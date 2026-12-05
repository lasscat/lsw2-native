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
    /* ARM: ldr r2,[r1,#0x4c]; ldr r3,[r1,#0x6c]; ldr r0,[table, r2, lsl #2];
     * add r0,r3,r0 -- stride-4 table lookup at DS address 0x0210e1f8. */
    s32 index = DS_FIELD_R(s32, arg1, 0x4C);
    s32 base  = DS_FIELD_R(s32, arg1, 0x6C);
    s32 delta = DS_FIELD_R(s32, DS_ADDR(data_0210e1f8), (u32)index << 2);
    temp_r0 = base + delta;
    sp0                          = temp_r0;
    sp4                          = temp_r0;
    /* The two ARM stores to [sp,#0]/[sp,#4] are dead stack slots; keep them
     * present but mark them read so strict warning gates stay clean. */
    (void)sp0;
    (void)sp4;
    DS_FIELD_W(s32, arg1, 0x6C, temp_r0);
}
