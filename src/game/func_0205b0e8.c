/* Converted from lsw2-cpp (func_0205b0e8) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Game calls (exactly the frozen ARM set, in order):
 *   func_0205b174 (relo 0x20) then, only in the short branch,
 *   func_0205b4e8 (relo 0x6c). No other game call exists.
 */
ds_ptr func_0205b0e8(s32 arg0, ds_ptr arg1) {
    ds_ptr mark;
    ds_ptr buf;      /* ARM stack frame sp+0..sp+0x13 */
    ds_ptr sp10;
    s32 temp_r1;
    ds_ptr result;

    mark = ds_stack_mark();
    buf = ds_stack_alloc(0x14u);

    /* ARM: r0=arg0, r1=arg1, r2=sp+0x10 (&sp10), r3=sp+5 (&sp5),
     * [sp]=sp+4 (&sp4). The three output addresses are DS addresses. */
    temp_r1 = func_0205b174((ds_ptr) arg0, arg1,
                            buf + 0x10u, buf + 0x5u, buf + 0x4u);

    /* ARM: ldr r3,[sp,#0x10] -> sp10; mov r1,r0 -> temp_r1. */
    sp10 = DS_FIELD_R(ds_ptr, buf, 0x10u);
    if ((sp10 == 0u) ||
        ((u32) DS_FIELD_R(u16, sp10, 0xCu) < (u32) DS_FIELD_R(u16, arg1, 0u))) {
        /* ARM: ldrh r3,[r5]; ldr r2,[data_020fe55c];
         * strh r3,[sp,#8]; str r2,[sp,#12]; str sp+8,[sp];
         * ldrb r2,[sp,#5]; ldrb r3,[sp,#4]; mov r0,r4; bl func_0205b4e8. */
        DS_FIELD_W(u16, buf, 0x8u, DS_FIELD_R(u16, arg1, 0u));
        DS_FIELD_W(s32, buf, 0xCu, DS_GLOBAL(s32, data_020fe55c));
        result = func_0205b4e8((ds_ptr) arg0, (ds_ptr) temp_r1,
                               (s32) DS_FIELD_R(u8, buf, 0x5u),
                               (s32) DS_FIELD_R(u8, buf, 0x4u),
                               buf + 0x8u);
        ds_stack_restore(mark);
        return (ds_ptr) ((u32) result + 0xCu);
    }
    /* ARM: add r0, r3, #0xc. */
    result = (ds_ptr) ((u32) sp10 + 0xCu);
    ds_stack_restore(mark);
    return result;
}
