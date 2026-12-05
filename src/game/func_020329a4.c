/* Converted from lsw2-cpp (func_020329a4) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Lowered decl-only C++ vtable class Entity to DS_VCALL; vtable stays in ROM. */

void func_020329a4(ds_ptr self) {
    ds_ptr p = DS_FIELD_R(ds_ptr, self, 0x4); /* ldr r2, [r4, #0x4] */

    /* ldr r0,[r2,#0x8]; orr r0,r0,#0x200; str r0,[r2,#0x8] */
    DS_FIELD_R(u32, p, 0x8) |= 0x200u;

    /* str r1,[sp,#0]; ldr r0,[r4,#0x4]; mov r2,#1; ldr ip,[r0,#0];
       ldr ip,[ip,#0x24]; blx ip   -- r0=p, r1=0, r2=1, r3=0, [sp]=0 */
    DS_VCALL(p, 0x24u, void (*)(ds_ptr, u32, u32, u32, u32), p, 0u, 1u, 0u, 0u);

    /* ldrb r0,[r4,#0x1c]; cmp r0,#0; addeq/popeq -> return */
    if (DS_FIELD_R(u8, self, 0x1c) == 0) {
        return;
    }

    /* ldr r0,[r4,#0x4]; add r0,r0,#0x5e0; bl func_0202cb68; str r0,[r4,#0x10] */
    DS_FIELD_W(u32, self, 0x10, func_0202cb68(p + 0x5e0u));
    /* ldr r0,[r4,#0x4]; add r0,r0,#0x5e0; bl func_0202cb7c; str r0,[r4,#0x14] */
    DS_FIELD_W(u32, self, 0x14, func_0202cb7c(p + 0x5e0u));
}
