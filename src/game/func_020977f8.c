/* Converted from lsw2-cpp (func_020977f8) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* 16-byte message payload built at sp+0x38 (kind 2) / sp+0x1C (kind 3). */
typedef struct Payload977F8 {
    u32 f0;                     /* +0x00 */
    u32 f4;                     /* +0x04 */
    u32 f8;                     /* +0x08 */
    u32 fc;                     /* +0x0C */
} Payload977F8;

/* 1-byte message payload built at sp+0x00 (fallback kind). */
typedef struct SmallPayload977F8 {
    u8 b;                       /* +0x00 */
} SmallPayload977F8;

void func_020977f8(ds_ptr arg0, ds_ptr arg1) {
    ds_ptr mark;
    ds_ptr buf;
    ds_ptr o;
    u8 kind;
    s32 r;

    /* ARM: sub sp, sp, #0x54 -- one local frame; payloads live at +0x38 / +0x1C / +0. */
    mark = ds_stack_mark();
    buf = ds_stack_alloc(0x54u);

    /* mov r5,r0; ldrb r0,[r5,#0x2d]; mov r4,r1 */
    o = arg1;
    kind = DS_FIELD_R(u8, arg0, 0x2Du);
    if (kind == 2u) {
        /* ldr r0,.L_02097938(data_027e02a8); ldr r0,[r0,#0]; tst #0x40;
           mov r0,r4; bne .L_02097834 */
        if ((DS_GLOBAL(u32, data_027e02a8) & 0x40u) == 0u) {
            /* mov r1,#5; bl func_02004b78 */
            func_02004b78(o, 5);
        } else {
            /* ldr r1,[r0,#0]; ldr r1,[r1,#8]; blx r1 (vtable slot 0x08, receiver o) */
            r = DS_VCALL(o, 0x08u, s32 (*)(ds_ptr), o);
            /* str r0,[sp,#0x38] */
            DS_FIELD_W(u32, buf, 0x38u, (u32)r);
            /* ldr r1,[r4,#0x6a0]; str r1,[sp,#0x3c] */
            DS_FIELD_W(u32, buf, 0x3Cu, DS_FIELD_R(u32, o, 0x6A0u));
            /* ldr r1,[r4,#0x6a4]; str r1,[sp,#0x40]; add r2,sp,#0x38 */
            DS_FIELD_W(u32, buf, 0x40u, DS_FIELD_R(u32, o, 0x6A4u));
            /* ldr r4,[r4,#0x6a8]; str r4,[sp,#0x44] */
            DS_FIELD_W(u32, buf, 0x44u, DS_FIELD_R(u32, o, 0x6A8u));
            /* ldr r0,.L_0209793c(data_0210794c); mov r1,#0x17; mov r3,#0xff */
            func_020b04f0(DS_ADDR(data_0210794c), 0x17u, buf + 0x38u, 0xFFu);
        }
    } else if (kind == 3u) {
        if ((DS_GLOBAL(u32, data_027e02a8) & 0x40u) == 0u) {
            /* mov r1,#0x29; bl func_02004b78 */
            func_02004b78(o, 0x29);
        } else {
            r = DS_VCALL(o, 0x08u, s32 (*)(ds_ptr), o);
            DS_FIELD_W(u32, buf, 0x1Cu, (u32)r);
            DS_FIELD_W(u32, buf, 0x20u, DS_FIELD_R(u32, o, 0x6A0u));
            DS_FIELD_W(u32, buf, 0x24u, DS_FIELD_R(u32, o, 0x6A4u));
            DS_FIELD_W(u32, buf, 0x28u, DS_FIELD_R(u32, o, 0x6A8u));
            func_020b04f0(DS_ADDR(data_0210794c), 0x18u, buf + 0x1Cu, 0xFFu);
        }
    } else if (DS_FIELD_R(u16, o, 0xCu) == 1u) {
        /* ldrh r0,[r4,#0xc]; cmp #1; bne .L_02097928 */
        if ((DS_GLOBAL(u32, data_027e02a8) & 0x40u) == 0u) {
            /* add r0,r4,#0x500; ldrsb r1,[r0,#0xda] (o+0x5DA, SIGN-extended);
               ldr r0,.L_02097940(data_02104d90); bl func_020871d8 */
            func_020871d8(DS_ADDR(data_02104d90), DS_FIELD_R(s8, o, 0x5DAu));
        } else {
            /* ldrb r4,[r4,#0x5da] (ZERO-extended); strb r4,[sp,#0x0];
               ldr r0,.L_0209793c; add r2,sp,#0; mov r1,#0x3b; mov r3,#0xff */
            DS_FIELD_W(u8, buf, 0x0u, DS_FIELD_R(u8, o, 0x5DAu));
            func_020b04f0(DS_ADDR(data_0210794c), 0x3Bu, buf + 0x0u, 0xFFu);
        }
    }
    /* .L_02097928: mov r0,r5; bl func_02096684 */
    func_02096684(arg0);
    ds_stack_restore(mark);
}
