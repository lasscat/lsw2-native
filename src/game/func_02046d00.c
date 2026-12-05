/* Converted from lsw2-cpp (func_02046d00) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Decl-only C++ vtable class Entity lowered to DS_VCALL; vtable in ROM. */

void func_02046d00(ds_ptr self, u8 arg1) {
    /* cmp r1,#0x1f; addeq/popeq -> return */
    if (arg1 == 0x1f) {
        return;
    }
    DS_FIELD_W(u8, self, 0x16, arg1); /* strb r1,[r4,#0x16] */
    DS_FIELD_W(u8, self, 0x1a, 0);    /* mov r2,#0; strb r2,[r4,#0x1a] */

    /* ldrb r1,[r4,#0x16]; ldr r0,.L_02046d7c (data_020ed2e9);
       ldrb r1,[r0,r1,lsl #0x4] -- byte load, index * 0x10 */
    u8 idx = DS_FIELD_R(u8, self, 0x16);
    u8 value = DS_FIELD_R(u8, DS_ADDR(data_020ed2e9), (u32)idx * 0x10u);
    if (value != 0xf5) { /* cmp r1,#0xf5; beq .L_02046d50 */
        /* str r2,[sp,#0] (arg5=0); ldr r0,[r4,#4]; mov r3,#1;
           ldr ip,[r0,#0]; ldr ip,[ip,#0x24]; blx ip
           r0=obj, r1=value, r2=0, r3=1, [sp]=0 */
        ds_ptr obj = DS_FIELD_R(ds_ptr, self, 0x4);
        DS_VCALL(obj, 0x24u, void (*)(ds_ptr, u32, u32, u32, u32),
                 obj, (u32)value, 0u, 1u, 0u);
    }

    /* ldrb r1,[r4,#0x16]; ldr r0,.L_02046d80 (data_020ed2ec);
       ldr r2,[r0,r1,lsl #0x4] -- word load of a 32-bit NDS fn address */
    idx = DS_FIELD_R(u8, self, 0x16);
    ds_ptr fn_va = DS_FIELD_R(ds_ptr, DS_ADDR(data_020ed2ec), (u32)idx * 0x10u);
    if (fn_va == 0) { /* cmp r2,#0; addeq/popeq -> return */
        return;
    }
    /* mov r0,r4; mov r1,#1; blx r2 */
    DS_ICALL(fn_va, void (*)(ds_ptr, u32), self, 1u);
}
