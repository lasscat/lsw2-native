/* Converted from lsw2-cpp (func_02046b24) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_02046b24(ds_ptr self) {
    func_02046bb8(self, 1); /* mov r1,#1 / bl func_02046bb8 */
    if (DS_FIELD_R(u8, self, 0xeu) != 0) { /* ldrb r0,[r4,#0xe] / beq */
        DS_FIELD_W(u8, self, 0xdu, 5u); /* mov r0,#5 / strb */
        ds_ptr entity = DS_FIELD_R(ds_ptr, self, 0x4u); /* ldr r0,[r4,#4] */
        DS_FIELD_W(u8, self, 0x16u, (u8)func_0208e190(entity)); /* strb r0 */
        DS_FIELD_W(u8, self, 0x1bu, 1u); /* mov r0,#1 / strb */
        u8 state = DS_FIELD_R(u8, self, 0x16u); /* ldrb r0,[r4,#0x16] */
        if (state == 7u) { /* cmp r0,#7 / moveq r0,#0x1b / strbeq */
            DS_FIELD_W(u8, self, 0x16u, 0x1bu);
        }
        state = DS_FIELD_R(u8, self, 0x16u); /* ldrb r3,[r4,#0x16] (reload) */
        /* ldr r1,.L(data_020ed2eb) / ldrb r1,[r1,r3,lsl#4] : byte at table+state*16 */
        s32 arg1 = (s32)DS_FIELD_R(u8, DS_ADDR(data_020ed2eb), (u32)state * 0x10u);
        /* ldr r4,[entity+0] = vtable; ldr r4,[vtable+0x24] = slot 36;
           args r0=entity, r1=arg1, r2=1, r3=1 (mov r3,r2), [sp]=0 */
        DS_VCALL(entity, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32),
                 entity, arg1, 1, 1, 0);
    } else {
        DS_FIELD_W(u8, self, 0xdu, 0u); /* mov r0,#0 / strb r0,[r4,#0xd] */
    }
}
