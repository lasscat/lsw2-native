/* Converted from lsw2-cpp (func_0200f650) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Lowered decl-only C++ vtable class Init to DS_VCALL (vtable slot 0x24). */

void func_0200f650(void) {
    /* r10(i)=0, r7=0xffff, r8=data_02101b1c, r4=data_027e02a4,
     * r5=0, r6=1, r9=0x18, r11=3 */
    for (s32 i = 0; i < 2; i++) {
        /* mov r0,r9 / mov r1,r11 / mov r2,#4 / bl func_0205e4f8 */
        ds_ptr block = func_0205e4f8(0x18u, 3u, 4);

        /* ldr r3,[r4,#0] / str r0,[r8, r3, lsl#2] -> table[idx] = block (word) */
        u32 idx = (u32)DS_GLOBAL(s32, data_027e02a4);
        DS_FIELD_W(u32, DS_ADDR(data_02101b1c), idx * 4u, block);

        /* r1(j)=0, r2(offset)=0 ; .L_0200f694 loop while j < 2 */
        u32 offset = 0u;
        for (u32 j = 0u; j < 2u; j++) {
            /* ldr r0,[r4,#0] / ldr r0,[r8, r0, lsl#2] -> block = table[idx] (word)
             * add r0,r0,r2 -> block + offset */
            ds_ptr b = DS_FIELD_R(u32, DS_ADDR(data_02101b1c),
                                  (u32)DS_GLOBAL(s32, data_027e02a4) * 4u);
            /* strh r7,[r0,#0x4] / strh r7,[r0,#0x6] -> half stores of 0xffff */
            DS_FIELD_W(u16, b + offset, 0x4, 0xffffu);
            DS_FIELD_W(u16, b + offset, 0x6, 0xffffu);
            /* add r2,r2,#0xc */
            offset += 0xcu;
        }

        /* ldr r0,[r4,#0] / cmp r0,#0 / streq r6(=1),[r4,#0] / strne r5(=0),[r4,#0] */
        if (DS_GLOBAL(s32, data_027e02a4) == 0) {
            DS_GLOBAL(s32, data_027e02a4) = 1;
        } else {
            DS_GLOBAL(s32, data_027e02a4) = 0;
        }
        /* cmp r10,#2 / blt .L_0200f674 */
    }

    /* ldr r0,.L_0200f734/.L_0200f738/.L_0200f73c ; mov r1,#0x10 ; bl func_0205d55c */
    func_0205d55c(DS_ADDR(data_021019f4), 0x10);
    func_0205d55c(DS_ADDR(data_02101a64), 0x10);
    func_0205d55c(DS_ADDR(data_027e0308), 0x10);

    /* ldr r0,.L_0200f73c (obj = &data_027e0308) / mov r1,#4
     * ldr r2,[r0,#0] (vtable) / ldr r2,[r2,#0x24] / blx r2 -> slot 0x24 */
    ds_ptr obj = DS_ADDR(data_027e0308);
    DS_VCALL(obj, 0x24u, void (*)(ds_ptr, s32), obj, 4);

    /* ldr r0,.L_0200f740 / mov r1,#0 / str r1,[r0,#0] */
    DS_FIELD_W(u32, DS_ADDR(data_021019d8), 0x0, 0u);
}
