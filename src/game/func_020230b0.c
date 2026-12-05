/* Converted from lsw2-cpp (func_020230b0) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_020230b0(ds_ptr obj_va, ds_ptr arg1) {
    ds_ptr t;
    ds_ptr p;
    u16 v;
    s32 hw, hh, cx, cy, cz, x1, x2, z;

    /* ldr r4,[r9,#0]; cmp r4,#0; addeq/popeq -> early return */
    t = DS_FIELD_R(ds_ptr, arg1, 0x0);
    if (t == 0u) {
        return;
    }

    /* Loads taken before any branch, exactly as in the ARM prologue block. */
    p  = DS_FIELD_R(ds_ptr, obj_va, 0x20);
    v  = DS_FIELD_R(u16, t, 0xc);
    hw = DS_FIELD_R(s32, p, 0x28);
    cx = DS_FIELD_R(s32, obj_va, 0xb0);
    cy = DS_FIELD_R(s32, obj_va, 0xb8);
    cz = DS_FIELD_R(s32, obj_va, 0xb4);
    hh = DS_FIELD_R(s32, p, 0x30);
    x1 = DS_FIELD_R(s32, t, 0xb0);
    x2 = DS_FIELD_R(s32, t, 0xb8);
    z  = DS_FIELD_R(s32, t, 0xb4);

    /* cmp r1,#1; beq .L_02023294; cmp r1,#4; popne */
    if (v != 1u) {
        u16 w;

        if (v != 4u) {
            return;
        }
        /* add r0,r4,#0x200; ldrh r3,[r0,#0x12] */
        w = DS_FIELD_R(u16, t, 0x212);

        if (w == 0x56u) {
            /* .L_02023144 fall: cmp r3,#0x56 */
            DS_FIELD_W(s32, obj_va, 0x194, 0);
            func_02001990(t, 0);
            DS_FIELD_W(ds_ptr, obj_va, 0x224, t);
            return;
        }
        if (w == 0x12fu && DS_FIELD_R(u16, obj_va, 0x212) == 0x130u) {
            DS_FIELD_W(s32, obj_va, 0x194, 0);
            func_02001990(t, 0);
            DS_FIELD_W(ds_ptr, obj_va, 0x224, t);
            return;
        }
        if (w == 0xa9u && DS_FIELD_R(u16, obj_va, 0x212) == 0xa8u) {
            /* ldrh r3,[r2,#0x10]; orr #1; strh [r2,#0x10] */
            DS_FIELD_W(u16, obj_va, 0x210,
                       (u16)(DS_FIELD_R(u16, obj_va, 0x210) | 1u));
            DS_FIELD_W(s32, obj_va, 0x194, 0);
            /* mov r0,r4; mov r1,#0; bl func_02001990 */
            func_02001990(t, 0);
            DS_FIELD_W(ds_ptr, obj_va, 0x224, t);
            return;
        }
        if (w == 0x8du && DS_FIELD_R(u16, obj_va, 0x212) == 0x8cu) {
            /* ldrh r2,[r0,#0x10]; orr #1; strh [r0,#0x10] */
            DS_FIELD_W(u16, obj_va, 0x210,
                       (u16)(DS_FIELD_R(u16, obj_va, 0x210) | 1u));
            DS_FIELD_W(s32, obj_va, 0x194, 0);
            /* ldr r0,[r9,#0]; bl func_02001990 */
            func_02001990(t, 0);
            DS_FIELD_W(ds_ptr, obj_va, 0x224, t);
            return;
        }
        if (w == 0x7du && DS_FIELD_R(u16, obj_va, 0x212) == 0x6eu) {
            /* mov r2,#0; mov r0,r10; str r2,[sp,#0]; ldr r5,[r0];
             * ldr r5,[r5,#0x24]; blx r5 -> vtable slot 0x24 (v24) */
            DS_VCALL(obj_va, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32),
                     obj_va, 0x33, 0, 1, 0);
            /* strb #0x1a,[r10,#0x214] */
            DS_FIELD_W(u8, obj_va, 0x214, 0x1au);
            DS_FIELD_W(u16, obj_va, 0x210,
                       (u16)(DS_FIELD_R(u16, obj_va, 0x210) | 1u));
            DS_FIELD_W(s32, obj_va, 0x194, 0);
            func_02001990(t, 0);
            DS_FIELD_W(ds_ptr, obj_va, 0x224, t);
            /* bic r2,[r10,#0x8],#0x120; str r2,[r10,#0x8] (store before popeq) */
            DS_FIELD_W(s32, obj_va, 0x8,
                       DS_FIELD_R(s32, obj_va, 0x8) & ~(s32)0x120);
            /* add r0,r10,#0x60; ldr r1,.L_02023370; cmp r0,r1 */
            if ((obj_va + 0x60u) != DS_ADDR(data_020ff9b4)) {
                ds_ptr data_va = DS_ADDR(data_020ff9b4);
                /* ldr r0,[r1,#0/4/8]; str into obj+0x60/0x64/0x68 */
                DS_FIELD_W(s32, obj_va, 0x60, DS_FIELD_R(s32, data_va, 0x0));
                DS_FIELD_W(s32, obj_va, 0x64, DS_FIELD_R(s32, data_va, 0x4));
                DS_FIELD_W(s32, obj_va, 0x68, DS_FIELD_R(s32, data_va, 0x8));
            }
            /* ARM pops at the end of the 0x7d/0x6e path (.L_02023338); keep the
             * explicit return so control flow and return count stay unchanged. */
            return;
        }
        return;
    }

    /* .L_02023294: add r0,r4,#0xce; add r0,r0,#0x500; bl func_0204a880 */
    if (func_0204a880(t + 0x5ceu) == 0) {
        return;
    }

    /* Bounds checks; exact ARM comparison directions and operand order.
     * cx=obj+0xb0 (r11), cy=obj+0xb8 (r6), cz=obj+0xb4 (sp+0x8),
     * x1=t+0xb0 (r7), x2=t+0xb8 (r8), z=t+0xb4 (sp+0x4). */
    if (x1 >= cx + hw && x2 >= cy + hh) {
        return;
    }
    if (x1 <= cx - hw && x2 >= cy + hh) {
        return;
    }
    if (x1 <= cx - hw && x2 <= cy - hh) {
        return;
    }
    if (x1 >= cx + hw && x2 <= cy - hh) {
        return;
    }
    if (x1 <= cx + hw && x2 <= cy + hh) {
        if (x1 >= cx - hw && x2 >= cy - hh) {
            return;
        }
    }
    if (z >= cz + 0x3000) {
        return;
    }

    /* ldr r0,[r10,#0x21c]; add #1; str; ldr r0,[r9,#0]; str [r10,#0x220] */
    DS_FIELD_W(s32, obj_va, 0x21c, DS_FIELD_R(s32, obj_va, 0x21c) + 1);
    DS_FIELD_W(ds_ptr, obj_va, 0x220, t);
}
