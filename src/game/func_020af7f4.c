/* Converted from lsw2-cpp (func_020af7f4) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/*
 * Read the global object pointer from data_0210b348, query its slot-0x2c
 * method for a signed limit n, then count the set bits of the u16 word at
 * +0x66 of the object returned by self's slot-0x00 method, for i in [0,n).
 */
u8 func_020af7f4(ds_ptr self) {
    /* ldr r1,=data_0210b348 ; ldr r0,[r1,#0] ; ldr r1,[r0,#0]
       ; ldr r1,[r1,#0x2c] ; blx r1 ; mov r5,r0 */
    ds_ptr gbl = DS_GLOBAL(ds_ptr, data_0210b348);
    s32 n = DS_VCALL(gbl, 0x2cu, s32 (*)(ds_ptr), gbl);

    /* mov r0,r4(self) ; ldr r2,[r0,#0] ; ldr r2,[r2,#0]
       ; mov r4,#0 ; mov r1,r4 ; blx r2 ; mov r4,#0 */
    u8 count = 0;
    ds_ptr obj2 = DS_VCALL(self, 0x0u, ds_ptr (*)(ds_ptr, s32), self, 0);
    /* cmp r5,#0 ; ldrh r3,[r0,#0x66] ; mov r2,r4 ; ble skip */
    u16 bits = DS_FIELD_R(u16, obj2, 0x66u);
    for (s32 i = 0; i < n; i++) {
        /* tst r3,r1,lsl r2 ; addne r0,r4,#1 ; andne r4,r0,#0xff */
        if (bits & ((u16)1u << i)) {
            count = (u8)(count + 1u);
        }
    }
    return count;
}
