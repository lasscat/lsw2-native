/* Converted from lsw2-cpp (func_0200fa74) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_0200fa74(ds_ptr self) {
    ds_ptr node = DS_FIELD_R(ds_ptr, self, 4); /* ldr r0, [r4, #0x4] */

    while (node != 0) { /* cmp r0, #0x0 / beq .L_0200faac, reloaded via .L_0200faa0 */
        ds_ptr obj = DS_FIELD_R(ds_ptr, node, 0); /* ldr r0, [r0, #0x0] */
        if (obj != 0) { /* cmp r0, #0x0 / beq .L_0200faa0 */
            DS_VCALL(obj, 0x04u, void (*)(ds_ptr), obj); /* ldr r1,[r0,#0x0]; ldr r1,[r1,#0x4]; blx r1 */
        }
        node = DS_FIELD_R(ds_ptr, self, 4); /* ldr r0, [r4, #0x4] / bne .L_0200fa88 */
    }
    DS_VCALL(self, 0x18u, void (*)(ds_ptr), self); /* mov r0,r4; ldr r1,[r0,#0x0]; ldr r1,[r1,#0x18]; blx r1 */
    if (self == DS_ADDR(data_021019f4)) { /* ldr r0,.L_0200fadc; cmp r4,r0; popne */
        func_0205e234(DS_ADDR(data_02101b38)); /* ldr r0,.L_0200fae0; bl func_0205e234 */
        func_0205d7a4(DS_ADDR(data_027e0308)); /* ldr r0,.L_0200fae4; bl func_0205d7a4 */
    }
}
