/* Converted from lsw2-cpp (func_02010828) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_02010828(ds_ptr self_va, ds_ptr arg1, s32 arg2, s32 arg3, u8 arg4) {
    /* movs r5,r1 / addeq/popeq : early return when arg1 == 0 */
    if (arg1 == 0) {
        return;
    }

    ds_ptr sub_va = self_va + 0xd4u; /* add r0,r6,#0xd4 (sub-object receiver) */
    u16 old_state = DS_FIELD_R(u16, self_va + 0x100u, 0x82u); /* ldrh [r6+0x182] */
    /* ldrb ip,[sp,#0x18] / str ip,[sp,#0] : arg4 is the 5th virtual-call arg */
    DS_VCALL(sub_va, 0x08u, void (*)(ds_ptr, ds_ptr, s32, s32, u8),
             sub_va, arg1, arg2, arg3, arg4); /* ldr [sub+0]/[+8]/blx r0=sub,
                                                r1=arg1, r2=arg2, r3=arg3, sp=arg4 */

    u16 state = DS_FIELD_R(u16, self_va + 0x100u, 0x82u); /* ldrh [r6+0x182] */
    if (state == 0u || state == 9u) { /* cmp #0 / cmpne #9 / bne */
        u32 f = DS_FIELD_R(u16, self_va, 0xcu); /* ldrh [r6,#0xc] */
        if (f - 1u <= 1u) { /* sub #1 / cmp #1 / bhi (unsigned) */
            if (old_state != state) { /* cmp r4,r1 / beq */
                u32 v = DS_FIELD_R(u32, self_va, 0x148u); /* ldr [r6,#0x148] */
                u32 shifted = 0u; /* moveq r0,#0 */
                if (v != 0u) {
                    /* ldr r0,[v+8] / ldrh r0,[+4] / lsl r0,#0xc */
                    ds_ptr p = DS_FIELD_R(ds_ptr, v, 0x8u);
                    shifted = (u32)DS_FIELD_R(u16, p, 0x4u) << 12;
                }
                s32 range = (s32)shifted >> 12; /* asr r0,#0xc */
                s32 r = func_02062a7c(0, range - 1); /* r0=0, r1=range-1 */
                /* lsl r1,r0,#0xc / str r1,[sp,#4] / bl func_0209f948
                   with r0 = sub_va; s32 second arg per prototype ds_ptr,s32,... */
                func_0209f948(sub_va, (s32)((u32)r << 12));
            }
        }
    }

    u16 w = DS_FIELD_R(u16, arg1, 0x0u); /* ldrh r0,[r5,#0] */
    /* ARM: cmp #0x78 / bcc b8 (calls func_02010a24 when w < 0x78), cmp #0xa0 /
     * addls+popls epilogue (returns only when 0x78 <= w <= 0xa0). */
    if (w < 0x78u || w > 0xa0u) {
        func_02010a24(self_va, DS_FIELD_R(u16, arg1, 0x4u)); /* r0=self, r1=[arg1+4] */
    }
}
