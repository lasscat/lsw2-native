/* Converted from lsw2-cpp (func_0209007c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/*
 * `self+0x390` and the two global objects at data_02101a64 / data_021019f4
 * are DS virtual addresses whose word at +0 is a vtable pointer.  Dispatch
 * their observed slots 0x08 / 0x0c with `event` as the second argument.
 */
void func_0209007c(ds_ptr self, ds_ptr event, u8 arg) {
    /* strb r2,[r4,#0xe]  (byte store) */
    DS_FIELD_W(u8, event, 0xeu, arg);

    /* ldr r3,[r0,#0x3cc] ; mov ip,#1 ; tst r3,ip,lsl r2 ; popne */
    if (((u32)1u << arg) & DS_FIELD_R(u32, self, 0x3ccu)) {
        return;
    }

    /* add r0,r0,#0x390 ; ldr r2,[r0,#0] ; ldr r2,[r2,#8] ; blx r2 */
    {
        ds_ptr obj = self + 0x390u;
        DS_VCALL(obj, 0x8u, void (*)(ds_ptr, ds_ptr), obj, event);
    }

    /* ldr r0,[r4,#8] ; and r0,r0,#4 ; cmp r0,#4 ; bne .L_020900cc */
    if ((DS_FIELD_R(u32, event, 0x8u) & 0x4u) == 0x4u) {
        /* ldr r0,=data_02101a64 ; mov r1,r4 ; ldr r2,[r0,#0] ; ldr r2,[r2,#0xc] ; blx r2 */
        DS_VCALL(DS_ADDR(data_02101a64), 0xcu, void (*)(ds_ptr, ds_ptr),
                 DS_ADDR(data_02101a64), event);
    }

    /* ldr r0,=data_021019f4 ; mov r1,r4 ; ldr r2,[r0,#0] ; ldr r2,[r2,#0xc] ; blx r2 */
    DS_VCALL(DS_ADDR(data_021019f4), 0xcu, void (*)(ds_ptr, ds_ptr),
             DS_ADDR(data_021019f4), event);
}
