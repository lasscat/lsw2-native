/* Converted from lsw2-cpp (func_02050b48) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Lowered decl-only C++ vtable class Entity to DS_VCALL (vtable slot 0x24). */

ds_ptr func_02050b48(ds_ptr obj, s32 arg1, s32 arg2) {
    /* r6=obj, r5=arg1, r4=arg2, r3=.L_02050c3c (data_02107890);
     * ldrb [r6,#0xa/b/c/d/e/f] -> strh [data_02107890,#0xa6/a8/aa/ac/ae/b0] */
    DS_FIELD_W(u16, DS_ADDR(data_02107890), 0xa6, DS_FIELD_R(u8, obj, 0xa));
    DS_FIELD_W(u16, DS_ADDR(data_02107890), 0xa8, DS_FIELD_R(u8, obj, 0xb));
    DS_FIELD_W(u16, DS_ADDR(data_02107890), 0xaa, DS_FIELD_R(u8, obj, 0xc));
    DS_FIELD_W(u16, DS_ADDR(data_02107890), 0xac, DS_FIELD_R(u8, obj, 0xd));
    DS_FIELD_W(u16, DS_ADDR(data_02107890), 0xae, DS_FIELD_R(u8, obj, 0xe));
    DS_FIELD_W(u16, DS_ADDR(data_02107890), 0xb0, DS_FIELD_R(u8, obj, 0xf));

    /* sub sp,#0x10 ; r1 = sp+4 (ds_ptr passed to func_020508f8)
     * ldrsh [r6,#0x4/#0x2/#0x0] / lsl #0xc -> z,y,x ; str [sp,#0xc/#8/#4]
     * ldrh [r6,#8] / str [sp,#0] (5th arg slot) */
    ds_ptr mark = ds_stack_mark();
    ds_ptr local = ds_stack_alloc(0x10u);
    DS_FIELD_W(u32, local, 0x0, DS_FIELD_R(u16, obj, 0x8));
    DS_FIELD_W(s32, local, 0x4, DS_FIELD_R(s16, obj, 0x0) << 12);
    DS_FIELD_W(s32, local, 0x8, DS_FIELD_R(s16, obj, 0x2) << 12);
    DS_FIELD_W(s32, local, 0xc, DS_FIELD_R(s16, obj, 0x4) << 12);

    /* mov r0,#0x48 / ldrb r2,[r6,#0x11] / ldrb r3,[r6,#0x12]
     * bl func_020508f8 -> res (r7) ; 5th arg = [sp,#0] = (u16)[obj,#8] */
    ds_ptr res = func_020508f8(0x48, local + 0x4u,
                               DS_FIELD_R(u8, obj, 0x11),
                               DS_FIELD_R(u8, obj, 0x12),
                               (s32)DS_FIELD_R(u16, obj, 0x8));

    /* ldr r0,.L_02050c40 (data_021098d0) / mov r1,r7 / r2=r5 / r3=r4
     * bl func_02083cd8 */
    func_02083cd8(DS_ADDR(data_021098d0), res, arg1, arg2);

    /* ldrb r0,[r6,#0x13] / cmp r0,#0 / beq .L_02050c24 */
    if (DS_FIELD_R(u8, obj, 0x13) != 0u) {
        /* add r0,r7,#0x5e0 / mov r1,#0xb / bl func_0202c498 */
        func_0202c498(res + 0x5e0u, 0xb);
        /* str r1(=0),[sp,#0] ; ldr r4,[res,#0] ; ldr r4,[r4,#0x24] ;
         * mov r1,#9 / mov r3,#1 / blx r4 -> slot 0x24, receiver res */
        DS_VCALL(res, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), res, 9, 1, 1, 0);
    }

    /* .L_02050c24: ldrb r1,[r6,#0x10] / mov r0,r7 / bl func_02003998 */
    func_02003998(res, DS_FIELD_R(u8, obj, 0x10));

    ds_stack_restore(mark);
    /* mov r0,r7 */
    return res;
}
