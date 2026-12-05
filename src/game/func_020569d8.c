/* Converted from lsw2-cpp (func_020569d8) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/*
 * arg1 is a DS-side byte array; its elements are read with byte-width field
 * access.  Stack word [sp,#0] is the 5th argument of the slot-0x24 virtual
 * (value 0) and of func_020941bc (value 1), reproduced as a normal C argument.
 */
void func_020569d8(s32 arg0, ds_ptr arg1) {
    /* ldrb r1,[r5,#0] ; ldrb r2,[r5,#1] ; bl func_02067080 ; movs r4,r0 */
    ds_ptr obj = (ds_ptr)func_02067080(arg0,
                                       (u32)DS_FIELD_R(u8, arg1, 0x0u),
                                       (u32)DS_FIELD_R(u8, arg1, 0x1u));
    if (obj == 0) {
        return; /* popeq */
    }

    /* str r2(#0),[sp,#0] ; ldrb r1,[r5,#2] ; ldr ip,[ip,#0x24] ; blx ip */
    DS_VCALL(obj, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32),
             obj, (s32)DS_FIELD_R(u8, arg1, 0x2u), 0, 1, 0);

    /* mov r0,#0x10 ; r1,#0 ; r2,#4 ; bl func_0205e80c ; cmp r0,#0 ; popeq */
    ds_ptr p = func_0205e80c(0x10u, 0u, 4);
    if (p == 0) {
        return;
    }

    /* str r1(#1),[sp,#0] ; ldrb r3,[r5,#3] ; mov r1,r4 ; r2,#0 ; bl func_020941bc */
    func_020941bc(p, (s32)obj, 0, (s32)DS_FIELD_R(u8, arg1, 0x3u), 1);
}
