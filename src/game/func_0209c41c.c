/* Converted from lsw2-cpp (func_0209c41c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_0209c41c(ds_ptr self) {
    /* add r0,r6,#0x2c / mov r1,#0 / bl func_0205365c */
    func_0205365c(self + 0x2cu, 0);

    for (u8 i = 0; i < 4u; i++) { /* and r5,r0,#0xff / cmp r5,#4 / blo */
        /* add r0,r6,r5,lsl#2 : self + i*4 */
        ds_ptr slot_va = self + (u32)i * 0x4u;
        ds_ptr a = DS_FIELD_R(ds_ptr, slot_va, 0x90u); /* ldr r0,[r0,#0x90] */
        if (a != 0) {
            DS_VCALL(a, 0x04u, void (*)(ds_ptr), a); /* ldr [+0]/[+4]/blx, r0=a */
        }
        DS_FIELD_W(ds_ptr, slot_va, 0x90u, 0u); /* str r4(=0),[r0,#0x90] */

        ds_ptr b = DS_FIELD_R(ds_ptr, slot_va, 0xa0u); /* ldr r0,[r0,#0xa0] */
        if (b != 0) {
            DS_VCALL(b, 0x04u, void (*)(ds_ptr), b);
        }
        DS_FIELD_W(ds_ptr, slot_va, 0xa0u, 0u); /* str r7(=0),[r1,#0xa0] */
    }

    ds_ptr extra = DS_FIELD_R(ds_ptr, self, 0xb4u); /* ldr r0,[r6,#0xb4] */
    if (extra != 0) {
        DS_VCALL(extra, 0x04u, void (*)(ds_ptr), extra);
    }
    DS_FIELD_W(ds_ptr, self, 0xb4u, 0u); /* mov r0,#0 / str r0,[r6,#0xb4] */
}
