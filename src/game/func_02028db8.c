/* Converted from lsw2-cpp (func_02028db8) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/*
 * Frozen ARM layout/authority (jobs/func_02028db8/arm.txt):
 *   r5 = self (arg0)
 *   obj = func_0205e80c(0x1bc=444, 3, 4); beq skip on zero
 *   literal 02028ea4 -> data_020fdbb0 @ 0x020fdbb0
 *   ldr r0,[r0,#0x8]  -> word at data_020fdbb0+0x8  (into q.c at sp+0x20)
 *   q @ sp+0x18: [+0]=0x1000, [+4]=0x1000, [+8]=word above
 *   s @ sp+0x4 : strh halfwords [+0]=[+2]=[+4]=0
 *   p = word [self+0x8]; if p != 0 then p -= 4
 *   r @ sp+0xc: func_02029398(r, p)
 *   big @ sp+0x24 (0x48B): func_020accac(big, r, s, q)
 *   obj = func_0200ff50(obj, 0x200=512, 0x200-0xae=338, 0, big)
 *   word [self+0x14] = obj
 *   vtable slot 0x24 (ldr r4,[r4,#0x24]/blx r4) on child=[self+0x14]:
 *       call(child, 0, 1, 1, 0) then call(child, 0x8a=138, 1, 1, 0)
 *
 * Local buffers are allocated in the DS scratch arena so their ds_ptr can be
 * handed to callees; field offsets mirror the ARM stack slots exactly.
 */
void func_02028db8(ds_ptr self) {
    ds_ptr mark;
    ds_ptr s_va;   /* Short3  : 3 halfwords, 8-byte slot */
    ds_ptr r_va;   /* Rect12  : 3 words */
    ds_ptr q_va;   /* Rect12  : 3 words */
    ds_ptr big_va; /* Big     : 0x48 bytes */
    ds_ptr obj;
    s32 p;

    mark   = ds_stack_mark();
    s_va   = ds_stack_alloc(0x8u);
    r_va   = ds_stack_alloc(0xcu);
    q_va   = ds_stack_alloc(0xcu);
    big_va = ds_stack_alloc(0x48u);

    obj = func_0205e80c(0x1bcu, 3u, 4);
    if (obj != 0) {
        /* ldr r0,[r0,#0x8] then str r0,[sp,#0x20] -- word load/store at +0x8 */
        DS_FIELD_W(s32, q_va, 0x8u, (s32)DS_FIELD_R(u32, DS_ADDR(data_020fdbb0), 0x8u));
        DS_FIELD_W(s32, q_va, 0x0u, 0x1000);
        DS_FIELD_W(s32, q_va, 0x4u, 0x1000);
        /* strh r1,[sp,#0x4/0x6/0x8] -- halfword stores */
        DS_FIELD_W(s16, s_va, 0x0u, 0);
        DS_FIELD_W(s16, s_va, 0x2u, 0);
        DS_FIELD_W(s16, s_va, 0x4u, 0);

        p = DS_FIELD_R(s32, self, 0x8u);
        if (p != 0) {
            p -= 4;
        }
        func_02029398(r_va, (ds_ptr)p);
        func_020accac(big_va, r_va, s_va, q_va);
        obj = func_0200ff50(obj, 0x200, 0x200 - 0xae, 0, (s32)big_va);
    }

    DS_FIELD_W(ds_ptr, self, 0x14u, obj);

    DS_VCALL(DS_FIELD_R(ds_ptr, self, 0x14u), 0x24u,
             void (*)(ds_ptr, s32, s32, s32, s32),
             DS_FIELD_R(ds_ptr, self, 0x14u), 0, 1, 1, 0);
    DS_VCALL(DS_FIELD_R(ds_ptr, self, 0x14u), 0x24u,
             void (*)(ds_ptr, s32, s32, s32, s32),
             DS_FIELD_R(ds_ptr, self, 0x14u), 0x8a, 1, 1, 0);

    ds_stack_restore(mark);
}
