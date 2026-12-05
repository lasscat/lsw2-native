/* Converted from lsw2-cpp (func_020734b0) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Sub-object at arg0 + 0xE000 (byte offsets relative to that sub-object). */
typedef struct Sub734B0 {
    u8 pad0[0xAA];
    u16 fAA;                    /* 0xAA (ldrh/str) */
    u16 fAC;                    /* 0xAC (ldrh/str) */
    u8 pad1;                    /* 0xAE */
    u8 fAF;                     /* 0xAF (ldrb/strb) */
    u8 pad2;                    /* 0xB0 */
    u8 fB1;                     /* 0xB1 (ldrb) */
} Sub734B0;

void func_020734b0(ds_ptr arg0) {
    ds_ptr mark;
    ds_ptr buf;
    ds_ptr sub;
    ds_ptr obj;

    /* ARM: sub sp, sp, #0x34 -> 52-byte sprintf buffer at sp+0. */
    mark = ds_stack_mark();
    buf = ds_stack_alloc(0x34u);

    /* add r0, r4, #0xe000 */
    sub = arg0 + 0xE000u;

    /* ldr r1,.L_020735f4; ldr r0,[r1,#0]; ldr r1,[r0,#0]; ldr r1,[r1,#0x1c]; blx r1
       -> vtable slot 0x1C (28), receiver = DS_GLOBAL(ds_ptr,data_021092f4) */
    obj = DS_GLOBAL(ds_ptr, data_021092f4);
    if (DS_VCALL(obj, 0x1Cu, s32 (*)(ds_ptr), obj) == 0) {
        /* ldrh r2,[r0,#0xaa]; ldr r0,[r1,#0]; cmp r0,r2; beq .L_02073500 */
        if (DS_GLOBAL(u32, data_02104d44) != DS_FIELD_R(u16, sub, 0xAAu)) {
            /* ldr r3,[r4,#0xa4]; ldr r1,.L_020735fc; add r0,sp,#0; bl sprintf */
            ds_sprintf(buf, DS_ADDR(data_020febd0),
                       DS_FIELD_R(u16, sub, 0xAAu), DS_FIELD_R(u32, arg0, 0xA4u));
        }
        /* ldrh r1,[r0,#0xaa]; ldr r0,.L_020735f8; str r1,[r0,#0] */
        DS_GLOBAL(u32, data_02104d44) = DS_FIELD_R(u16, sub, 0xAAu);
    } else {
        /* .L_02073514: same pattern with fAC at 0xAC */
        if (DS_GLOBAL(u32, data_02104d44) != DS_FIELD_R(u16, sub, 0xACu)) {
            ds_sprintf(buf, DS_ADDR(data_020febd0),
                       DS_FIELD_R(u16, sub, 0xACu), DS_FIELD_R(u32, arg0, 0xA4u));
        }
        DS_GLOBAL(u32, data_02104d44) = DS_FIELD_R(u16, sub, 0xACu);
    }

    /* .L_02073548: second vcall */
    obj = DS_GLOBAL(ds_ptr, data_021092f4);
    if (DS_VCALL(obj, 0x1Cu, s32 (*)(ds_ptr), obj) != 0) {
        /* ldrb r1,[r0,#0xaf]; cmp #0; bne .L_020735b0 */
        if (DS_FIELD_R(u8, sub, 0xAFu) == 0) {
            /* ldrb r0,[r0,#0xb1]; mov r2,#0; mov r3,#0xff; cmp #0; beq .L_020735a4 */
            if (DS_FIELD_R(u8, sub, 0xB1u) != 0) {
                func_020b04f0(DS_ADDR(data_0210794c), 4u, 0u, 0xFFu);
                /* mov r1,#1; strb r1,[r0,#0xaf] */
                DS_FIELD_W(u8, sub, 0xAFu, 1u);
            } else {
                /* .L_020735a4: mov r1,#5; bl func_020b04f0 */
                func_020b04f0(DS_ADDR(data_0210794c), 5u, 0u, 0xFFu);
            }
        }
    }

    /* .L_020735b0: third vcall */
    obj = DS_GLOBAL(ds_ptr, data_021092f4);
    if (DS_VCALL(obj, 0x1Cu, s32 (*)(ds_ptr), obj) != 0) {
        ds_stack_restore(mark);
        return;
    }
    /* ldrb r0,[r0,#0xaf]; cmp #0; addeq/popeq -> return */
    if (DS_FIELD_R(u8, sub, 0xAFu) == 0) {
        ds_stack_restore(mark);
        return;
    }
    /* mov r0,r4; bl func_02073750 */
    func_02073750(arg0);
    ds_stack_restore(mark);
}
