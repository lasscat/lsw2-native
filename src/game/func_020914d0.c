/* Converted from lsw2-cpp (func_020914d0) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* 0x38-byte element in the array at data_021019f4 (->obj / ->next at +0/+4). */
typedef struct Ent914D0 {
    ds_ptr obj;                 /* 0x00 */
    ds_ptr next;                /* 0x04 */
    u8 pad[0x30];               /* ..0x38 */
} Ent914D0;

void func_020914d0(ds_ptr arg0) {
    ds_ptr n;
    ds_ptr t;
    ds_ptr cand;
    ds_ptr it;
    ds_ptr e;
    u8 v;
    u8 type;
    u8 x;

    /* ldr r1,.L_020915f0(data_027e02a4); ldr r2,.L_020915f4(data_021019f4);
       ldr r3,[r1,#0]; mov r1,#0x38; mla r1,r3,r1,r2; ldr r4,[r1,#4] */
    n = DS_FIELD_R(ds_ptr,
                   DS_ADDR(data_021019f4) + (u32)DS_GLOBAL(s32, data_027e02a4) * 0x38u,
                   0x4u);
    /* cmp r4,#0; popeq -> for (; n != 0; n = n->next) */
    for (; n != 0; n = DS_FIELD_R(ds_ptr, n, 0x4u)) {
        /* ldr r6,[r4,#0]; mov r5,#0 */
        t = DS_FIELD_R(ds_ptr, n, 0x0u);
        cand = 0;
        /* ldrh r0,[r6,#0xc]; tst #1; beq .L_02091524 */
        if ((DS_FIELD_R(u16, t, 0xCu) & 1u) != 0) {
            /* add r0,r6,#0xce; add #0x500 (t+0x5ce); mov r5,r6 (cand=t) */
            cand = t;
            /* bl func_0204a880; cmp #0; bne .L_020915e0 */
            if (func_0204a880(t + 0x5CEu) != 0) {
                continue;
            }
        }
        /* ldr r1,[r6,#8]; ldr r0,.L_020915f8(0x802); tst; bne .L_020915e0 */
        if ((DS_FIELD_R(u32, t, 0x8u) & 0x802u) != 0) {
            continue;
        }
        /* ldrh r0,[r6,#0xc]; tst #2; bne .L_02091578 */
        if ((DS_FIELD_R(u16, t, 0xCu) & 2u) == 0) {
            /* cmp r5,#0; beq .L_020915e0 */
            if (cand == 0) {
                continue;
            }
            /* ldr r0,.L_020915fc(data_021027f8); ldrb r5,[r5,#0x5da];
               ldrb r0,[r0,#0x2a]; cmp; beq .L_020915e0 */
            v = DS_FIELD_R(u8, cand, 0x5DAu);
            if (v == DS_FIELD_R(u8, DS_ADDR(data_021027f8), 0x2Au)) {
                continue;
            }
            /* ldr r0,.L_02091600(data_027e02a8); ldr r0,[r0,#0]; tst #0x40;
               beq .L_02091578 */
            if ((DS_GLOBAL(u32, data_027e02a8) & 0x40u) != 0) {
                /* bl func_02073034; cmp r5,r0; blo .L_020915e0 (unsigned) */
                if (v < (u32)func_02073034()) {
                    continue;
                }
            }
        }
        /* .L_02091578: ldr r5,[r8,#4]; cmp #0; beq .L_020915e0 */
        it = DS_FIELD_R(ds_ptr, arg0, 0x4u);
        /* .L_02091584: do { ... } while (it != 0) */
        while (it != 0) {
            /* ldr r7,[r5,#0]; ldr r5,[r5,#4] */
            e = DS_FIELD_R(ds_ptr, it, 0x0u);
            it = DS_FIELD_R(ds_ptr, it, 0x4u);
            /* ldrb r0,[r7,#0x1c]; cmp #5; cmpne #8; bne .L_020915d8 */
            type = DS_FIELD_R(u8, e, 0x1Cu);
            if (type != 5u && type != 8u) {
                continue;
            }
            /* ldrb r0,[r7,#0x2d]; add #0xfe; and #0xff; cmp #1; bhi .L_020915d8 */
            x = (u8)(DS_FIELD_R(u8, e, 0x2Du) + 0xFEu);
            if (x > 1u) {
                continue;
            }
            /* mov r0,r7; ldr r2,[r0,#0]; add r1,r6,#0xb0; ldr r2,[r2,#0xc]; blx r2
               (vtable slot 0x0c, receiver e, arg t+0xb0); cmp #0; beq .L_020915d8 */
            if (DS_VCALL(e, 0x0Cu, s32 (*)(ds_ptr, ds_ptr), e, t + 0xB0u) == 0) {
                continue;
            }
            /* mov r0,r7; mov r1,r6; bl func_020976e0 */
            func_020976e0(e, t);
        }
    }
}
