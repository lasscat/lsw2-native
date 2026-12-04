/* Converted from lsw2-cpp (func_0205b41c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_0205b41c(s32 arg0, s16 arg1, s32 arg2) {
    ds_ptr mark;
    ds_ptr frame;
    ds_ptr sp4;

    /* ARM: sub sp, sp, #0x8 -> 8-byte frame; sp0 at +0 (half), sp4 at +4 (word). */
    mark = ds_stack_mark();
    frame = ds_stack_alloc(8);

    /* strh r1, [sp, #0x0] : sp0 = arg1 */
    DS_FIELD_W(s16, frame, 0, arg1);

    /* add r0, sp, #0x4 / add r2, sp, #0x0 / mov r1, r3 / bl func_0205af6c */
    func_0205af6c((ds_ptr)((u32)frame + 4u), arg0, frame);

    /* ldr r0, [sp, #0x4] : sp4 = *(ds_ptr *)(frame + 4) */
    sp4 = DS_FIELD_R(ds_ptr, frame, 4);

    /* ldr r0, [r0, #0x10] / str r4, [r0, #0x4] */
    DS_FIELD_W(s32, DS_FIELD_R(ds_ptr, sp4, 0x10), 4, arg2);

    /* add sp, sp, #0x8 */
    ds_stack_restore(mark);
}
