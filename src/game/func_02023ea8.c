/* Converted from lsw2-cpp (func_02023ea8) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

enum { ITEM_COUNT = 6 };        /* item pointers live at self+0x218, stride 4 */
enum { ANGLE_STEP = 0xb6 };     /* 182 = 0x10000 / 360 */

/* State machine on the byte at self+0x1bc. */
void func_02023ea8(ds_ptr self, s32 a1, ...) {
    switch (DS_FIELD_R(u8, self, 0x1bc)) {
        case 0:
            break;
        case 1: {
            u32 i;
            s32 count = 0;
            for (i = 0; i < ITEM_COUNT; i++) {
                /* item_at: add self, i, lsl #2 ; ldr [..,#0x218] */
                ds_ptr it = DS_FIELD_R(ds_ptr, self + i * 4u, 0x218);
                u16 cur = DS_FIELD_R(u16, it, 0xca);
                /* add r7,cur,#0xb6 ; lsl r7,#16 ; add r7,#0xb6,r7,lsr #16 */
                u32 acc = ((u32) cur + (u32) ANGLE_STEP) << 16;
                u16 next = (u16) ((u32) ANGLE_STEP + (acc >> 16));
                /* set_angle: cmp old,new ; strhne new,[it,#0xca] ; strbne 1,[it,#0xd0] */
                if (DS_FIELD_R(u16, it, 0xca) != next) {
                    DS_FIELD_W(u16, it, 0xca, next);
                    DS_FIELD_W(u8, it, 0xd0, 1);
                }
                /* sync_child: ldrh a,[it,#0xca] ; ldr child,[it,#0x20] ; strh a,[child,#0x34] */
                {
                    u16 a = DS_FIELD_R(u16, it, 0xca);
                    DS_FIELD_W(u16, DS_FIELD_R(ds_ptr, it, 0x20), 0x34, a);
                }
                if (DS_FIELD_R(u8, it, 0x1c0) != 0) {
                    count++;
                }
            }
            if (count >= ITEM_COUNT) {
                for (i = 0; i < ITEM_COUNT; i++) {
                    ds_ptr it = DS_FIELD_R(ds_ptr, self + i * 4u, 0x218);
                    DS_FIELD_W(s8, it, 0x1c1, -1);
                    /* item_action: blx [it]->vtable[0x24] with receiver it */
                    DS_VCALL(it, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), it, 0x33, 0, 1, 0);
                    DS_VCALL(it, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), it, 0x78, 0, 1, 0);
                }
                DS_FIELD_W(u8, self, 0x1bc, 2);
            }
            break;
        }
        case 2: {
            ds_ptr item0 = DS_FIELD_R(ds_ptr, self, 0x218);
            /* ldrh [item0+0x100,#0x4e] ; lsl #30 ; lsr #31 -> bit 1 */
            if ((((u32) DS_FIELD_R(u16, item0, 0x14e) << 30) >> 31) == 1u) {
                u32 i;
                for (i = 0; i < ITEM_COUNT; i++) {
                    ds_ptr it = DS_FIELD_R(ds_ptr, self + i * 4u, 0x218);
                    DS_VCALL(it, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), it, 0x35, 0, 1, 0);
                    DS_VCALL(it, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), it, 0x7a, 0, 1, 0);
                }
                DS_FIELD_W(u8, self, 0x1bc, 3);
            }
            break;
        }
        case 3:
            break;
    }
    /* add r1,sp,#0x3c ; ldr r1,[r1] ; mov r0,self ; bl func_02012744 */
    func_02012744(self, a1);
}
