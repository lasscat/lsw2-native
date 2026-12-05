/* Converted from lsw2-cpp (func_02059b94) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/*
 * Allocate an event object, conditionally install the vtable at data_020ff28c,
 * dispatch slot 0x04, copy four byte fields from `event` at obj+4/+8/+c/+e
 * (word, word, half, half stores), then register it.  `event` is a DS-side
 * byte array, so its elements use byte-width field reads.
 */
void func_02059b94(ds_ptr self, ds_ptr event) {
    DS_UNUSED(self);
    /* mov r0,#0x10 ; r1,#3 ; r2,#4 ; bl func_0205e80c ; movs r4,r0 */
    ds_ptr obj = func_0205e80c(0x10u, 3u, 4u);
    /* ldrne r0,=data_020ff28c ; strne r0,[r4,#0] */
    if (obj != 0) {
        DS_FIELD_W(ds_ptr, obj, 0x0u, DS_ADDR(data_020ff28c));
    }

    /* mov r0,r4 ; ldr r1,[r0,#0] ; ldr r1,[r1,#4] ; blx r1 */
    DS_VCALL(obj, 0x4u, void (*)(ds_ptr), obj);

    /* ldrb r2,[r5,#0] ; str r2,[r4,#4]  (byte read, word store) */
    DS_FIELD_W(u32, obj, 0x4u, DS_FIELD_R(u8, event, 0x0u));
    /* ldrb r2,[r5,#1] ; str r2,[r4,#8] */
    DS_FIELD_W(u32, obj, 0x8u, DS_FIELD_R(u8, event, 0x1u));
    /* ldrb r2,[r5,#2] ; strh r2,[r4,#0xc]  (half store) */
    DS_FIELD_W(u16, obj, 0xcu, DS_FIELD_R(u8, event, 0x2u));
    /* ldrb r2,[r5,#3] ; strh r2,[r4,#0xe] */
    DS_FIELD_W(u16, obj, 0xeu, DS_FIELD_R(u8, event, 0x3u));

    /* ldr r0,=data_02106d90 ; ldr r0,[r0,#0xad8] ; mov r1,r4 ; bl func_0207f56c */
    func_0207f56c(DS_FIELD_R(ds_ptr, DS_ADDR(data_02106d90), 0xad8u), obj);
}
