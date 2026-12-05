/* Converted from lsw2-cpp (func_0202600c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Lowered decl-only C++ vtable class Entity to DS_VCALL (vtable slot 0x24). */

ds_ptr func_0202600c(ds_ptr obj, s32 a1, s32 a2, s32 a3) {
    /* mov r5,r0 / mov r4,r1 / bl func_02011384 (r0..r3 pass through) */
    func_02011384(obj, (u32)a1, (u32)a2, a3);

    /* ldr r0,.L_020260fc / mov r2,#1 / str r0,[r5,#0] -> vtable ptr word store */
    DS_FIELD_W(ds_ptr, obj, 0x0, DS_ADDR(data_020fdae8));

    /* str r1(=0),[sp,#0] ; ldr ip,[obj,#0] ; ldr ip,[ip,#0x24] ; mov r1,#0x8a ;
     * mov r3,r2(=1) ; blx ip -> slot 0x24, receiver obj, args (0x8a,1,1,0) */
    DS_VCALL(obj, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), obj, 0x8a, 1, 1, 0);

    /* strb r1(=0),[r5,#0x1bc] ; ldr r1,.L_02026100 (0x162) ; strb r0(=1),[r5,#0x217]
     * sub r2,r0,#2 (=-1) ; strb r2,[r5,#0x216]/[r5,#0x218] */
    DS_FIELD_W(u8, obj, 0x1bc, 0u);
    DS_FIELD_W(u8, obj, 0x217, 1u);
    DS_FIELD_W(s8, obj, 0x216, -1);
    DS_FIELD_W(s8, obj, 0x218, -1);

    /* cmp r4(r1),r1(0x162) / bne .L_020260cc */
    if (a1 == 0x162) {
        /* bl func_02062ae4 (r0=1) ; cmp r0,#1 ; bne .L_020260a8 */
        if (func_02062ae4(1) == 1u) {
            /* strb r2(=1),[r5,#0x219] ; slot 0x24 with 0x8b */
            DS_FIELD_W(u8, obj, 0x219, 1u);
            DS_VCALL(obj, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), obj, 0x8b, 1, 1, 0);
        } else {
            /* .L_020260a8: strb r1(=0),[r5,#0x219] ; slot 0x24 with 0x8a */
            DS_FIELD_W(u8, obj, 0x219, 0u);
            DS_VCALL(obj, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), obj, 0x8a, 1, 1, 0);
        }
    } else {
        /* .L_020260cc: add r0,r5,#0x200 / ldrh r0,[r0,#0x12] (HALF at 0x212)
         * cmp r0,#0xed / bne skip */
        if (DS_FIELD_R(u16, obj, 0x212) == 0xed) {
            /* mov r1,#0x1b / ldr r0,.L_02026104 (func_02026364)
             * str r1,[r5,#0x84] / str r0,[r5,#0x18] (word stores) */
            DS_FIELD_W(s32, obj, 0x84, 0x1b);
            DS_FIELD_W(ds_ptr, obj, 0x18, DS_ADDR(func_02026364));
        }
    }

    /* .L_020260ec: mov r1,#0 / mov r0,r5 / strb r1,[r5,#0x21a] */
    DS_FIELD_W(u8, obj, 0x21a, 0u);
    /* pop ... ; r0 = r5 = obj */
    return obj;
}
