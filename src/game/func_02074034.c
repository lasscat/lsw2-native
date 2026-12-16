/* Converted from lsw2-cpp (func_02074034) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Lowered decl-only C++ vtable class Element to DS_VCALL (vtable slot 0x04). */

void func_02074034(ds_ptr self_va) {
    /* mov r6,r0 ; bl func_0205eb98 (r0 still self)
     * bl func_020aaeb4 (ds_ptr return in r0) ; bl func_020aa048 (r0 = that return) */
    game_state_clear_substate(self_va);
    /* Frozen bl order: func_0205eb98, func_020aaeb4, func_020aa048. Hoist the
     * nested call so source order matches the ARM relocation order. */
    {
        ds_ptr a = game_camera_get();
        func_020aa048(a);
    }

    /* ldr r0,.L_0207410c / .L_02074110 -> func_02053f80 ; mov r0,#1 -> func_02055c48 */
    func_02053f80(DS_ADDR(data_02101b78));
    func_02053f80(DS_ADDR(data_02101b98));
    func_02055c48(1);

    /* r5=0, r4=0; add r0,r6,r5,lsl#2 ; ldr r0,[r0,#0x98] -> element[i] */
    for (u32 i = 0; i < 2u; i++) {
        ds_ptr elem_off = 0x98u + (u32)i * 4u;
        ds_ptr e = DS_FIELD_R(ds_ptr, self_va, elem_off);
        if (e != 0u) {
            /* Frozen baseline keeps both null tests; the second beq in ARM is
             * redundant but the control-flow shape must stay unchanged. */
            if (e != 0u) {
                /* ldr r1,[e,#0] / ldr r1,[r1,#4] / blx r1 -> slot 0x04, receiver = e */
                DS_VCALL(e, 0x04u, void (*)(ds_ptr), e);
            }
            /* add r0,r6,r5,lsl#2 / str r4,[r0,#0x98] -> element[i] = 0 */
            DS_FIELD_W(ds_ptr, self_va, elem_off, 0u);
        }
    }

    /* ldr r0,.L_02074114 / mov r1,#4 / mov r2,#0 -> func_020ac278 */
    func_020ac278(DS_ADDR(data_027e0874), 4, 0);

    /* mov r0,#0 / ldr r2,.L_02074118 (0x7fff) / str r0,[sp,#0] / mov r1,#0x1f /
     * mov r3,#0x3f -> G3X_SetClearColor(0, 0x1f, 0x7fff, 0x3f, 0) */
    G3X_SetClearColor(0, 0x1f, 0x7fff, 0x3f, 0);

    /* ldr r4,[r6,#0x38] ; if != 0 -> func_0206d5a8(p), func_0205e84c(p) */
    ds_ptr p = DS_FIELD_R(ds_ptr, self_va, 0x38);
    if (p != 0u) {
        func_0206d5a8(p);
        func_0205e84c((s32)p);
    }
    /* ldr r4,[r6,#0x3c] ; if == 0 return ; else same two calls */
    p = DS_FIELD_R(ds_ptr, self_va, 0x3c);
    if (p == 0u) {
        return;
    }
    func_0206d5a8(p);
    func_0205e84c((s32)p);
}
