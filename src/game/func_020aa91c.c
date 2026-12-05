/* Converted from lsw2-cpp (func_020aa91c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Lowered decl-only C++ vtable class SubAA91C to DS_VCALL (vtable slot 0x08).
 * New object layout: self 0x00, fields 0x04..0x0c, f10..f20 0x10..0x20,
 * type 0x24, flag28 0x28, flag29 0x29. Sub-object vtable at obj+0x394. */

ds_ptr func_020aa91c(ds_ptr obj, ds_ptr args_va, s32 type, s32 index, u8 a, u8 b) {
    /* mov r8,r0 / mov r7,r1 / mov r6,r2 / mov r5,r3 / mov r0,#0x2c
     * bl func_0205e824 / movs r4,r0 */
    ds_ptr p = func_0205e824(0x2cu);
    if (p != 0u) {
        /* str r1(=0) [r4,#4..#0x20] ; mov r0,#0xff ; strb [r4,#0x28] ; strb r1 [r4,#0x29] */
        DS_FIELD_W(u32, p, 0x4, 0u);
        DS_FIELD_W(u32, p, 0x8, 0u);
        DS_FIELD_W(u32, p, 0xc, 0u);
        DS_FIELD_W(u32, p, 0x10, 0u);
        DS_FIELD_W(u32, p, 0x14, 0u);
        DS_FIELD_W(u32, p, 0x18, 0u);
        DS_FIELD_W(u32, p, 0x1c, 0u);
        DS_FIELD_W(u32, p, 0x20, 0u);
        DS_FIELD_W(u8, p, 0x28, 0xffu);
        DS_FIELD_W(u8, p, 0x29, 0u);
    }

    /* .L_020aa970: mov r0,#0 ; str r0,[r4,#0x1c] ; cmp r6,#0 ; cmpne r6,#6 ; bne */
    DS_FIELD_W(u32, p, 0x1c, 0u);
    if ((type == 0 || type == 6) && DS_FIELD_R(u16, obj, 0x3a0) == 0) {
        /* add r0,r8,#0x300 ; ldrh r0,[r0,#0xa0] ; ldreq r0,[r0, r5, lsl#2] ; streq r0,[r4,#0x1c] */
        DS_FIELD_W(u32, p, 0x1c, DS_FIELD_R(u32, DS_ADDR(data_020ffbd4), (u32)index * 4u));
    }

    /* .L_020aa99c: ldr r1,.L_020aaa04 ; ldr r1,[r1, r5, lsl#2] ; str r1,[r4,#0x20] */
    DS_FIELD_W(u32, p, 0x20, DS_FIELD_R(u32, DS_ADDR(data_020ffbd4), (u32)index * 4u));

    /* add r0,r4,#4 ; cmp r0,r7 ; beq .L_020aa9cc */
    if (p + 4u != args_va) {
        /* ldr r0,[r7,#0/#4/#8] ; str r0,[r4,#4/#8/#0xc] */
        DS_FIELD_W(u32, p, 0x4, DS_FIELD_R(u32, args_va, 0x0));
        DS_FIELD_W(u32, p, 0x8, DS_FIELD_R(u32, args_va, 0x4));
        DS_FIELD_W(u32, p, 0xc, DS_FIELD_R(u32, args_va, 0x8));
    }

    /* .L_020aa9cc: add r0,r4,#4 ; str r0,[r4,#0]
     * ldrb r0,[sp,#0x18] (a) ; str r6,[r4,#0x24]
     * ldrb r1,[sp,#0x1c] (b) ; strb r0,[r4,#0x28] ; strb r1,[r4,#0x29] */
    DS_FIELD_W(u32, p, 0x0, p + 4u);
    DS_FIELD_W(u32, p, 0x24, (u32)type);
    DS_FIELD_W(u8, p, 0x28, a);
    DS_FIELD_W(u8, p, 0x29, b);

    /* add r0,r8,#0x394 ; ldr r2,[r0,#0] ; mov r1,r4 ; ldr r2,[r2,#8] ; blx r2
     * -> vtable slot 0x08, receiver = obj+0x394, argument = p */
    DS_VCALL(obj + 0x394u, 0x08u, void (*)(ds_ptr, ds_ptr), obj + 0x394u, p);

    /* mov r0,r4 */
    return p;
}
