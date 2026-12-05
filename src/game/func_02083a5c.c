/* Converted from lsw2-cpp (func_02083a5c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_02083a5c(ds_ptr self_va) {
    /* ldrb r0,[r5,#0x50] / cmp / ble : u8 count, signed loop compares */
    for (s32 i = 0; i < (s32)DS_FIELD_R(u8, self_va, 0x50u); i++) {
        /* ldr r0,[r5,r6,lsl#2] : word at self_va + i*4 */
        ds_ptr e = DS_FIELD_R(ds_ptr, self_va, (u32)i * 0x4u);
        if (e != 0) {
            DS_VCALL(e, 0x04u, void (*)(ds_ptr), e); /* ldr [+0]/[+4]/blx */
        }
        DS_FIELD_W(ds_ptr, self_va, (u32)i * 0x4u, 0u); /* str r4(=0) */
    }
    DS_FIELD_W(u8, self_va, 0x50u, 0u); /* strb r4(=0),[r5,#0x50] */

    /* ldr r0,.L(data_0210930c) then three chained word loads */
    ds_ptr a = DS_FIELD_R(ds_ptr, DS_ADDR(data_0210930c), 0x68u);
    ds_ptr b = DS_FIELD_R(ds_ptr, a, 0x38cu);
    ds_ptr c = DS_FIELD_R(ds_ptr, b, 0x4u);
    u16 n = DS_FIELD_R(u16, c, 0x40u); /* ldrh r7,[r0,#0x40] */

    ds_ptr list2;
    for (s32 i = 0; i < (s32)n; i++) { /* cmp r4,r7 / blt (signed) */
        list2 = DS_FIELD_R(ds_ptr, self_va, 0x54u); /* ldr r0,[r5,#0x54] */
        ds_ptr e = DS_FIELD_R(ds_ptr, list2, (u32)i * 0x4u); /* ldr [r0,r4,lsl#2] */
        if (e != 0) {
            func_0205e860((s32)e); /* bl func_0205e860(s32) */
        }
        DS_FIELD_W(ds_ptr, list2, (u32)i * 0x4u, 0u); /* str r6(=0) */
    }
    list2 = DS_FIELD_R(ds_ptr, self_va, 0x54u); /* ldr r0,[r5,#0x54] */
    if (list2 != 0) {
        func_0205e860((s32)list2); /* bl func_0205e860 */
    }
    DS_FIELD_W(ds_ptr, self_va, 0x54u, 0u); /* mov r0,#0 / str r0,[r5,#0x54] */
}
