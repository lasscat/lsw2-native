/* Converted from lsw2-cpp (func_02090584) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Lowered decl-only C++ vtable class Manager90584 to DS_VCALL (vtable slot 0x1c).
 *
 * HOLD REPAIR: restored the frozen baseline's branch shape and return count.
 * The prior attempt added an extra `if (arg2 == 0) return;` on the fast path;
 * ARM has only `cmp r4,#0` + popeq before the func_020675d8 call and one
 * unconditional return at the end of that path.
 */
void func_02090584(ds_ptr self, u16 arg1, u8 arg2) {
    /* ldr r3, .L_02090658 / ldr r0, [r3,#0] / tst r0,#0x40 */
    if ((DS_GLOBAL(s32, data_027e02a8) & 0x40) == 0 || func_02073044() > 2) {
        /* .L_020905b4: r5 = arg1 */
        if (arg1 != 0) {
            /* ldr r0,[r6,#0x38c] / ldr r0,[r0,#4] / add r0,#0x28 / bl func_0206763c */
            func_0206763c(DS_FIELD_R(u32, DS_FIELD_R(u32, self, 0x38c), 4) + 0x28u, arg1);
        }
        /* .L_020905d0: cmp r4,#0 ; popeq ; then func_020675d8 ; pop */
        if (arg2 != 0) {
            /* ldr r0,[r6,#0x38c] / ldr r0,[r0,#4] / add r0,#0x28 / bl func_020675d8 */
            func_020675d8(DS_FIELD_R(u32, DS_FIELD_R(u32, self, 0x38c), 4) + 0x28u, arg2);
        }
        return;
    }
    /* .L_020905f8: ldr r0,.L_0209065c / ldr r0,[r0,#0] -> obj_va
     * ldr r1,[r0,#0] / ldr r1,[r1,#0x1c] / blx r1 -> vtable slot 0x1c (receiver = obj_va) */
    {
        ds_ptr obj = DS_GLOBAL(ds_ptr, data_021092f4);
        if (DS_VCALL(obj, 0x1cu, s32 (*)(ds_ptr), obj) != 0) {
            return;
        }
    }
    /* cmp r5,#0 / cmpeq r4,#0 / popeq */
    if (arg1 == 0 && arg2 == 0) {
        return;
    }
    /* Local 0x1c-byte event buffer passed as a ds_ptr (strh [sp,#0], strb [sp,#2]/[sp,#3]). */
    {
        ds_ptr mark = ds_stack_mark();
        ds_ptr event_va = ds_stack_alloc(0x1cu);
        DS_FIELD_W(u16, event_va, 0x0, arg1);
        DS_FIELD_W(u8, event_va, 0x2, arg2);
        DS_FIELD_W(u8, event_va, 0x3, DS_FIELD_R(u8, DS_ADDR(data_021027f8), 0x2a));
        /* add r2,sp,#0 / mov r1,#0x1a / mov r3,#0xff / bl func_020b04f0 */
        func_020b04f0(DS_ADDR(data_0210794c), 0x1au, event_va, 0xffu);
        ds_stack_restore(mark);
    }
}
