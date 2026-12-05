/* Converted from lsw2-cpp (func_020552ac) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/*
 * Lowered decl-only C++ vtable class Obj552AC to DS_VCALL.
 * ARM (r0=arg0, r1=arg1, r2=arg2_va, r3=arg3_va,
 *     [sp+0x28]=arg4_va, [sp+0x2c]=arg5_va):
 *   6-word scratch buffer zeroed (str r2,[ip],#4 loop, 0x18 bytes)
 *   vcall(arg1, 0x04, (arg1, buf_va))
 *   *arg2_va = buf[0] >> (func_0201aaec()+5)   (sp+0x0)
 *   *arg3_va = buf[1] >> (func_0201aaec()+5)   (sp+0x4)
 *   *arg4_va = buf[4] >> (func_0201aaec()+5)   (sp+0x10)
 *   *arg5_va = buf[5] >> (func_0201aaec()+5)   (sp+0x14)
 *
 * HOLD REPAIR: the prior attempt replaced ARM's post-tested zeroing loop
 * (`str r2,[ip],#4; cmp ip,r0; blo`) with a for loop. The frozen baseline's
 * do/while shape is restored below; nothing else is changed.
 */
void func_020552ac(s32 arg0, ds_ptr arg1, ds_ptr arg2_va, ds_ptr arg3_va, ds_ptr arg4_va, ds_ptr arg5_va) {
    DS_UNUSED(arg0);
    ds_ptr mark = ds_stack_mark();
    ds_ptr buf = ds_stack_alloc(0x18u);
    u32 i = 0u;

    do {
        DS_FIELD_W(s32, buf, i * 4u, 0);
        i++;
    } while (i < 6u);

    DS_VCALL(arg1, 0x04u, void (*)(ds_ptr, ds_ptr), arg1, buf);

    s32 sh0 = func_0201aaec() + 5;
    DS_FIELD_W(s32, arg2_va, 0x0, DS_FIELD_R(s32, buf, 0x0) >> sh0);
    s32 sh1 = func_0201aaec() + 5;
    DS_FIELD_W(s32, arg3_va, 0x0, DS_FIELD_R(s32, buf, 0x4) >> sh1);
    s32 sh4 = func_0201aaec() + 5;
    DS_FIELD_W(s32, arg4_va, 0x0, DS_FIELD_R(s32, buf, 0x10) >> sh4);
    s32 sh5 = func_0201aaec() + 5;
    DS_FIELD_W(s32, arg5_va, 0x0, DS_FIELD_R(s32, buf, 0x14) >> sh5);

    ds_stack_restore(mark);
}
