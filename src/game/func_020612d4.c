/* Converted from lsw2-cpp (func_020612d4) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/*
 * Frozen ARM authority (jobs/func_020612d4/arm.txt), 0x020612d4 size 0x114:
 *   r10 = arg0; r9 = arg1; r8 = arg2.
 *   [arg0+0x4] = listA (word);  [arg0+0x3c] = listB (word);  sink @ arg0+0x38.
 *   LinkA/LinkB: [+0]=data (word), [+4]=next (word), [+8]=prev (word).
 *   EntryA: [+8]=key2 (word), [+0xc]=key1 (halfword, ldrh).
 *   EntryB: [+0]=key1 (word), [+4]=key2 (word).
 *   First loop: match on ldrh[e+0xc]==arg1 && word[e+8]==arg2;
 *       next = [a+8]; if next==0 { next=[a+4]; removed=1; }
 *       if e!=0: func_02062048(e); func_0205e84c(e);
 *       a = next; if a!=0 && removed==0: a = [a+4].
 *   Second loop: match on word[e+0]==arg1 && word[e+4]==arg2 && found==0;
 *       func_0205ab6c((u16)word[e+0]);
 *       next=[b+8]; if next==0 { next=[b+4]; removed=1; }
 *       vcall slot 0xc (ldr r2,[r2,#0xc]/blx r2) on sink@arg0+0x38,
 *           receiver=&sink, argument=e;
 *       func_0205e84c(e); found=1; b=next;
 *       if b!=0 && removed==0: b = [b+4].
 * No literal pool, no data symbols, no local buffers needing the scratch stack.
 */
void func_020612d4(ds_ptr arg0, s32 arg1, s32 arg2) {
    ds_ptr a;
    ds_ptr b;
    ds_ptr e;
    ds_ptr next;
    ds_ptr sink;
    s32 found;

    sink = arg0 + 0x38u;

    a = DS_FIELD_R(ds_ptr, arg0, 0x4u);
    while (a != 0) {
        s32 removed = 0; /* ARM: r5 = r4, r4 == 0 for the whole first loop */
        e = DS_FIELD_R(ds_ptr, a, 0x0u);
        if ((s32)DS_FIELD_R(u16, e, 0xcu) == arg1 &&
            DS_FIELD_R(s32, e, 0x8u) == arg2) {
            next = DS_FIELD_R(ds_ptr, a, 0x8u);
            if (next == 0) {
                next = DS_FIELD_R(ds_ptr, a, 0x4u);
                removed = 1;
            }
            if (e != 0) {
                (void)func_02062048((s32)e);
                func_0205e84c((s32)e);
            }
            a = next;
        }
        if (a != 0 && removed == 0) {
            a = DS_FIELD_R(ds_ptr, a, 0x4u);
        }
    }

    found = 0;
    b = DS_FIELD_R(ds_ptr, arg0, 0x3cu);
    while (b != 0) {
        s32 removed = 0; /* ARM: r7 = r11, r11 == 0 for the whole second loop */
        e = DS_FIELD_R(ds_ptr, b, 0x0u);
        if (DS_FIELD_R(s32, e, 0x0u) == arg1 &&
            DS_FIELD_R(s32, e, 0x4u) == arg2 &&
            found == 0) {
            /* lsl r0,r1,#0x10 / lsr r0,r0,#0x10 -> (u16) of the full word at e+0 */
            func_0205ab6c((u32)(u16)DS_FIELD_R(u32, e, 0x0u));
            next = DS_FIELD_R(ds_ptr, b, 0x8u);
            if (next == 0) {
                next = DS_FIELD_R(ds_ptr, b, 0x4u);
                removed = 1;
            }
            /* receiver = &sink (arg0+0x38); slot 0xc = vtable[3]; arg = e */
            DS_VCALL(sink, 0xcu, void (*)(ds_ptr, ds_ptr), sink, e);
            func_0205e84c((s32)e);
            found = 1;
            b = next;
        }
        if (b != 0 && removed == 0) {
            b = DS_FIELD_R(ds_ptr, b, 0x4u);
        }
    }
}
