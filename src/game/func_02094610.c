/* Converted from lsw2-cpp (func_02094610) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Decl-only C++ struct/vtable class lowered to DS_VCALL; vtables stay in ROM. */

void func_02094610(ds_ptr obj) {
    /* ldr r4,[r6,#0x4]; cmp r4,#0; beq .L_02094640 */
    ds_ptr node = DS_FIELD_R(ds_ptr, obj, 0x4);
    if (node != 0) {
        do {
            /* ldr r0,[r4,#0x0]; cmp r0,#0; beq .L_02094634 */
            s32 data = (s32)DS_FIELD_R(ds_ptr, node, 0x0);
            if (data != 0) {
                func_0205e84c(data); /* bl func_0205e84c */
            }
            node = DS_FIELD_R(ds_ptr, node, 0x4); /* ldr r4,[r4,#0x4] */
        } while (node != 0); /* cmp r4,#0; bne .L_02094624 */
    }

    /* mov r0,r6; ldr r1,[r0,#0]; ldr r1,[r1,#0x18]; blx r1 */
    DS_VCALL(obj, 0x18u, void (*)(ds_ptr), obj);
    /* add r0,r6,#0x38; ldr r1,[r0,#0]; ldr r1,[r1,#0x18]; blx r1 */
    DS_VCALL(obj + 0x38u, 0x18u, void (*)(ds_ptr), obj + 0x38u);

    /* add r5,r6,#0xb0; mov r4,#0; loop: mov r0,r5; bl func_020653d4;
       add r4,#1; cmp r4,#4; add r5,#0x10; blo loop */
    for (u32 i = 0; i < 4u; i++) {
        func_020653d4((ds_ptr)((u32)obj + 0xb0u + i * 0x10u));
    }

    DS_FIELD_W(u8, obj, 0xf7, 0); /* mov r0,#0; strb r0,[r6,#0xf7] */
}
