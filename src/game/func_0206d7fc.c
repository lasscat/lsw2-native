/* Converted from lsw2-cpp (func_0206d7fc) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_0206d7fc(ds_ptr arg0, s8 arg1) {
    ds_ptr mark;
    ds_ptr a;
    ds_ptr b;

    DS_FIELD_W(s8, arg0, 0x20, arg1);
    mark = ds_stack_mark();               /* sub sp, sp, #0x20 */
    if (arg1 & 0xFF) {
        a = ds_stack_alloc(8);            /* add r1, sp, #0x18 */
        DS_FIELD_W(s32, a, 0, 0x666);     /* str r3, [sp, #0x18] (literal 0x666) */
        DS_FIELD_W(s32, a, 4, 0);         /* str r2, [sp, #0x1c] */
        func_0205375c(arg0 + 8, a);       /* add r0, r4, #0x8 */
        b = ds_stack_alloc(8);            /* add r1, sp, #0x10 */
        DS_FIELD_W(s32, b, 0, 0x800);     /* str r3, [sp, #0x10] */
        DS_FIELD_W(s32, b, 4, 0);         /* str r2, [sp, #0x14] */
        func_0205375c(arg0 + 0x10, b);    /* add r0, r4, #0x10 */
        ds_stack_restore(mark);           /* add sp, sp, #0x20 */
        return;
    }
    a = ds_stack_alloc(8);                /* add r1, sp, #0x8 */
    DS_FIELD_W(s32, a, 0, 0);             /* str r2, [sp, #0x8] */
    DS_FIELD_W(s32, a, 4, 0);             /* str r2, [sp, #0xc] */
    func_0205375c(arg0 + 8, a);           /* add r0, r4, #0x8 */
    b = ds_stack_alloc(8);                /* add r1, sp, #0x0 */
    DS_FIELD_W(s32, b, 0, 0);             /* str r2, [sp, #0x0] */
    DS_FIELD_W(s32, b, 4, 0);             /* str r2, [sp, #0x4] */
    func_0205375c(arg0 + 0x10, b);        /* add r0, r4, #0x10 */
    ds_stack_restore(mark);               /* add sp, sp, #0x20 */
}
