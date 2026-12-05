/* Converted from lsw2-cpp (func_0205de08) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Decl-only C++ vtable class lowered to DS_VCALL; vtable stays in ROM data. */

void func_0205de08(ds_ptr obj) {
    ds_ptr var_r6 = DS_FIELD_R(ds_ptr, obj, 0x4); /* ldr r6, [r7, #0x4] */
    if (var_r6 != 0) { /* cmp r6,#0; beq .L_0205de78 */
        s32 var_r4 = 0; /* mov r4, #0 */
        ds_ptr var_r5;
        do {
            ds_ptr var_r1 = var_r6; /* mov r1, r6 */
            if (var_r1 != 0) { /* cmp r6,#0; subne r1,r6,#4 */
                var_r1 = var_r1 - 0x4u;
            }
            if (var_r1 != 0) { /* cmp r1,#0; addne r1,r1,#4 */
                var_r1 = var_r1 + 0x4u;
            }
            /* mov r0,r7; ldr r3,[r0,#0]; ldr r3,[r3,#0x1c]; blx r3
               r0=obj, r1=var_r1, r2=var_r4(0) */
            var_r5 = DS_VCALL(obj, 0x1cu, ds_ptr (*)(ds_ptr, ds_ptr, s32),
                              obj, var_r1, var_r4);
            if (var_r6 != 0) { /* cmp r6,#0; subne r6,r6,#4 */
                var_r6 = var_r6 - 0x4u;
            }
            /* ldr r0,[r7,#0x14]; mov r1,r6; bl func_0205e310 */
            func_0205e310(DS_FIELD_R(ds_ptr, obj, 0x14), var_r6);
            /* ldrh r0,[r7,#0xc]; sub r0,r0,#1; strh r0,[r7,#0xc] */
            DS_FIELD_W(u16, obj, 0xc, (u16)(DS_FIELD_R(u16, obj, 0xc) - 1u));
            var_r6 = var_r5; /* mov r6, r5 */
        } while (var_r5 != 0); /* cmp r5,#0; bne .L_0205de20 */
    }
    /* mov r0,r7; bl func_0205d568 */
    func_0205d568(obj);
}
