/* Converted from lsw2-cpp (func_0203b4f0) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Decl-only C++ vtable class Entity lowered to DS_VCALL; vtable in ROM. */

void func_0203b4f0(ds_ptr self) {
    /* ldr r2,[r4,#0x18]; ldr r0,.L_0203b570; mov r1,#1; bl func_0205d060;
       cmp r0,#0; ldrbeq r0,[r4,#0xd]; cmpeq r0,#1; popne */
    if (game_input_is_held((s32)DS_ADDR(data_021027f8), 1, DS_FIELD_R(s32, self, 0x18)) == 0 &&
        DS_FIELD_R(u8, self, 0xd) == 1) {
        /* mov r0,r4; mov r1,#0; bl func_0203b574 */
        func_0203b574(self, 0);
        /* mov r0,#2; strb r0,[r4,#0xd] */
        DS_FIELD_W(u8, self, 0xd, 2);

        /* ldr r0,[r4,#4] -> obj; str r2,[sp,#0] (5th arg 0);
           mov r1,#0x19; ldr ip,[r0,#0]; mov r3,#1; ldr ip,[ip,#0x24]; blx ip
           r0=obj, r1=0x19, r2=0, r3=1, [sp]=0 */
        ds_ptr obj = DS_FIELD_R(ds_ptr, self, 0x4);
        DS_VCALL(obj, 0x24u, void (*)(ds_ptr, u32, u32, u32, u32),
                 obj, 0x19u, 0u, 1u, 0u);

        /* ldr r0,[r4,#4]; mov r1,#0; str r1,[r0,#0x194] */
        DS_FIELD_W(u32, obj, 0x194, 0);
        /* ldr r0,[r4,#4]; str r1,[r0,#0x64] */
        DS_FIELD_W(u32, obj, 0x64, 0);
    }
}
