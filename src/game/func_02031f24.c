/* Converted from lsw2-cpp (func_02031f24) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/*
 * Frozen ARM authority (jobs/func_02031f24/arm.txt), 0x02031f24 size 0x94:
 *   r4 = self (arg0). Stack: [sp+0x1c]=arg3 (a3), [sp+0x20]=arg4 (a4),
 *   [sp+0x24]=arg5 (a5), [sp+0x28]=arg6 (a6, halfword).
 *   literal 02031fb0 -> data_020fdbc4 (0x020fdbc4), 02031fb4 -> data_020fddcc
 *   (0x020fddcc); both verified rtype-2 relocations, stored as ds_ptr words.
 *   Field writes (exact widths, in ARM order):
 *     word[+0]=data_020fdbc4; word[+4]=a1; byte[+0xc]=0; byte[+0xd]=0;
 *     word[+0]=data_020fddcc (second write overwrites the first);
 *     word[+0x10]=a2; word[+0x14]=a3; word[+0x18]=0;
 *     half[+0x1c]=a6; half[+0x1e]=(u16)a4; half[+0x20]=(u16)a5.
 *   Vcall: obj = word[self+4] (=a1); vtable = word[obj+0];
 *     slot 0x3c (ldr r3,[r3,#0x3c]/blx r3, instr 27); args in ARM order:
 *     r0 = &result (hidden return pointer, sub sp,#4), r1 = obj (this),
 *     r2 = halfword[self+0x20] (=a5). Result word -> word[self+0x18].
 *   Return value: r0 = r4 (self) at epilogue.
 * The 4-byte hidden-return buffer is allocated in the DS scratch stack so its
 * ds_ptr can be the first argument of DS_VCALL; restored before the single return.
 */
ds_ptr func_02031f24(ds_ptr self_va, ds_ptr a1, s32 a2, ds_ptr a3,
                     s32 a4, s32 a5, u16 a6, ...) {
    ds_ptr mark;
    ds_ptr result_va;
    ds_ptr result;

    mark = ds_stack_mark();
    result_va = ds_stack_alloc(0x4u);

    DS_FIELD_W(ds_ptr, self_va, 0x0u, DS_ADDR(data_020fdbc4));
    DS_FIELD_W(ds_ptr, self_va, 0x4u, a1);
    DS_FIELD_W(u8, self_va, 0xcu, 0);
    DS_FIELD_W(u8, self_va, 0xdu, 0);
    DS_FIELD_W(ds_ptr, self_va, 0x0u, DS_ADDR(data_020fddcc));
    DS_FIELD_W(s32, self_va, 0x10u, a2);
    DS_FIELD_W(ds_ptr, self_va, 0x14u, a3);
    DS_FIELD_W(s32, self_va, 0x18u, 0);
    DS_FIELD_W(u16, self_va, 0x1cu, a6);
    DS_FIELD_W(u16, self_va, 0x1eu, (u16)a4);
    DS_FIELD_W(u16, self_va, 0x20u, (u16)a5);

    DS_VCALL(a1, 0x3cu, void (*)(ds_ptr, ds_ptr, u16),
             result_va, a1, (u16)a5);
    result = DS_FIELD_R(ds_ptr, result_va, 0x0u);
    DS_FIELD_W(ds_ptr, self_va, 0x18u, result);

    ds_stack_restore(mark);
    return self_va;
}
