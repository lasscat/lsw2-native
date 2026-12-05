/* Converted from lsw2-cpp (func_02056828) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Decl-only C++ class lowered; vtable (data_020ff2b4) stays in ROM data. */

void func_02056828(s32 arg0, ds_ptr arg1_va) {
    /* ldrb r1,[r6,#2]; ldrb r2,[r6,#3]; bl func_02067080; movs r4,r0 */
    s32 entity = func_02067080(arg0, DS_FIELD_R(u8, arg1_va, 0x2), DS_FIELD_R(u8, arg1_va, 0x3));
    if (entity == 0) { /* popeq {r4,r5,r6,pc} */
        return;
    }

    /* mov r0,#0x10; mov r1,#3; mov r2,#4; bl func_0205e80c; movs r5,r0 */
    ds_ptr effect = func_0205e80c(0x10u, 3u, 4);
    if (effect != 0) { /* ldrne r0,.L_02056898; strne r0,[r5,#0] */
        DS_FIELD_W(ds_ptr, effect, 0x0, DS_ADDR(data_020ff2b4));
    }

    /* mov r0,r5; ldr r1,[r0,#0]; ldr r1,[r1,#4]; blx r1 */
    DS_VCALL(effect, 0x04u, void (*)(ds_ptr), effect);

    /* ldrh r2,[r6,#0]; strh r2,[r5,#0xc] */
    DS_FIELD_W(u16, effect, 0xc, DS_FIELD_R(u16, arg1_va, 0x0));
    /* str r4,[r5,#4] */
    DS_FIELD_W(u32, effect, 0x4, (u32)entity);
    /* ldrb r2,[r6,#4]; strh r2,[r5,#0xe] */
    DS_FIELD_W(u16, effect, 0xe, DS_FIELD_R(u8, arg1_va, 0x4));

    /* ldr r0,.L_0205689c; mov r1,r5; ldr r0,[r0,#0xad8]; bl func_0207f56c */
    func_0207f56c(DS_FIELD_R(ds_ptr, DS_ADDR(data_02106d90), 0xad8), effect);
}
