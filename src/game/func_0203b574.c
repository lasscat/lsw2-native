/* Converted from lsw2-cpp (func_0203b574) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Decl-only C++ vtable classes lowered to DS_VCALL slots 0x30/0x34/0x24.
 * The original vtables remain in the ROM data. */

/* One-word aggregate: func_0209f948 reloads its second argument from the
 * incoming register save area (ldr r1,[sp,#4]), so it is passed by value. */
typedef struct {
    s32 v;} UnkVal;

void func_0203b574(ds_ptr self, s32 arg1) {
    ds_ptr e = DS_FIELD_R(ds_ptr, self, 0x4u);        /* ldr r2,[r5,#4] */
    u16 v = DS_FIELD_R(u16, e, 0x180u);               /* add r0,r2,#0x100; ldrh [r0,#0x80] */
    UnkVal sp4;
    ds_ptr p;

    if ((v == 0x11u) && (arg1 != 0)) {                /* cmp r1,#0x11; bne; cmpne/popne */
        return;
    }
    if (((u32)v == DS_FIELD_R(u32, self, 0x1cu)) && (arg1 == 0)) {
        return;                                       /* cmp r1,r0; cmpeq r4,#0; popeq */
    }

    /* [sp,#4]: s32 value loaded from [e+0x148] (or 0) before any call. */
    p = DS_FIELD_R(ds_ptr, e, 0x148u);
    if (p != 0u) {
        sp4.v = DS_FIELD_R(s32, p, 0u);
    } else {
        sp4.v = 0;
    }

    /* ARM: cmp r4,#0; ldrne r0,[r2,#0xe0]; cmpne r0,#0; beq .L_0203b5e4 */
    if (arg1 != 0) {
        ds_ptr q = DS_FIELD_R(ds_ptr, e, 0xe0u);
        if (q != 0u) {
            func_02064fa0(q);
        }
    }

    /* r0=e, r1=(arg1!=0 ? 0x11 : self->0x1c), r2=0; ldr r3,[r3,#0x30]; blx r3 */
    DS_VCALL(e, 0x30u, void (*)(ds_ptr, s32, s32), e,
             (arg1 != 0) ? 0x11 : (s32)DS_FIELD_R(u32, self, 0x1cu), 0);

    if (arg1 == 0) {
        /* .L_0203b5e4 tail: [sp,#8] is a 12-byte local buffer whose ds_ptr is
         * passed to both func_0201c7a0 and func_020ab574. */
        ds_ptr mark = ds_stack_mark();
        ds_ptr sp8 = ds_stack_alloc(12u);
        u16 v2;
        s32 yaw;

        v2 = DS_FIELD_R(u16, e, 0x180u);              /* ldrh [e+0x100,#0x80] */
        yaw = func_0201ca1c(v2);                     /* bl func_0201ca1c; mov r1,r0 */
        func_020ab40c((s32)(e + 0xd8u), (u16)yaw);    /* bl func_020ab40c */
        func_0201c7a0(sp8, self + 0x24u);             /* add r0,sp,#8; add r1,r5,#0x24 */
        func_020ab574(e + 0xd8u, (s32)sp8, 1);        /* r1=sp+8, r2=1 */

        ds_stack_restore(mark);
    }

    /* .L_0203b648: r0=e, r1=1; ldr r2,[r2,#0x34]; blx r2 */
    DS_VCALL(e, 0x34u, void (*)(ds_ptr, s32), e, 1);

    /* [sp,#0]=0; r0=e, r1=0x19, r2=0, r3=1; ldr r4,[r4,#0x24]; blx r4 */
    DS_VCALL(e, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), e, 0x19, 0, 1, 0);

    /* r0=e+0xd4, r1=[sp,#4] by-value one-word aggregate (two args only) */
    func_0209f948(e + 0xd4u, sp4.v);
}
