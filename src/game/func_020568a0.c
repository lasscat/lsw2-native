/* Converted from lsw2-cpp (func_020568a0) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Decl-only C++ vtable class Cls568 lowered to DS_VCALL; vtable in ROM. */

void func_020568a0(s32 arg0, ds_ptr arg1_va) {
    /* mov r5,r1; ldrb r1,[r5,#0]; ldrb r2,[r5,#1]; bl func_02067080;
       cmp r0,#0; popeq */
    if (func_02067080(arg0, DS_FIELD_R(u8, arg1_va, 0x0), DS_FIELD_R(u8, arg1_va, 0x1)) == 0) {
        return;
    }

    /* mov r0,#0x10; mov r1,#3; mov r2,#4; bl func_0205e80c; movs r4,r0 */
    ds_ptr obj = func_0205e80c(0x10u, 3u, 4);
    if (obj != 0) { /* ldrne r0,.L_0205691c; strne r0,[r4,#0] */
        DS_FIELD_W(ds_ptr, obj, 0x0, DS_ADDR(data_020ff278));
    }

    /* mov r0,r4; ldr r1,[r0,#0]; ldr r1,[r1,#4]; blx r1 */
    DS_VCALL(obj, 0x04u, void (*)(ds_ptr), obj);

    /* ldrb r2,[r5,#0]; str r2,[r4,#4]   (byte -> word store) */
    DS_FIELD_W(u32, obj, 0x4, DS_FIELD_R(u8, arg1_va, 0x0));
    /* ldrb r2,[r5,#1]; str r2,[r4,#8]   (byte -> word store) */
    DS_FIELD_W(u32, obj, 0x8, DS_FIELD_R(u8, arg1_va, 0x1));
    /* ldrb r2,[r5,#2]; strh r2,[r4,#0xc] (byte -> half store) */
    DS_FIELD_W(u16, obj, 0xc, DS_FIELD_R(u8, arg1_va, 0x2));
    /* ldrb r2,[r5,#3]; strh r2,[r4,#0xe] (byte -> half store) */
    DS_FIELD_W(u16, obj, 0xe, DS_FIELD_R(u8, arg1_va, 0x3));

    /* ldr r0,.L_02056920 (data_02106d90); mov r1,r4; ldr r0,[r0,#0xad8];
       bl func_0207f56c */
    func_0207f56c(DS_FIELD_R(ds_ptr, DS_ADDR(data_02106d90), 0xad8), obj);
}
