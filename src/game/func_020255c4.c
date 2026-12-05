/* Converted from lsw2-cpp (func_020255c4) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Unknown virtuals keep their observed slot 0x24 (ldr ip, [ip, #0x24] / blx ip). */

void func_020255c4(ds_ptr obj, s32 arg1, ...) {
    switch (DS_FIELD_R(u8, obj, 0x1bc)) {
        case 0:
            /* ldrh r1, [obj+0x200, #0x12] == 0x161 and ldrb [obj, #0x214] == 7. */
            if (DS_FIELD_R(u16, obj, 0x212) == 0x161) {
                if (DS_FIELD_R(u8, obj, 0x214) == 7) {
                    DS_FIELD_W(u8, obj, 0x1bc, 1);
                    DS_FIELD_W(u16, obj, 0x1be, 0x3c);
                }
            }
            break;
        case 1:
            if (DS_FIELD_R(u16, obj, 0x212) == 0x161) {
                s16 v = DS_FIELD_R(s16, obj, 0x1be);
                DS_FIELD_W(s16, obj, 0x1be, v - 1);
                if (v == 0) {
                    DS_VCALL(obj, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), obj, 0x44, 0, 1, 1);
                    DS_FIELD_W(u8, obj, 0x1bc, 2);
                }
            }
            break;
        case 2:
            if (DS_FIELD_R(u16, obj, 0x212) == 0x161) {
                /* ldrh [obj+0x100,#0x4e]; lsl #0x1e; lsr #0x1f -> bit 1 at obj+0x14e. */
                u16 raw = DS_FIELD_R(u16, obj, 0x14e);
                if ((((u32) raw << 30) >> 31) == 1u) {
                    DS_VCALL(obj, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), obj, 0x52, 0, 1, 0);
                    DS_FIELD_W(u8, obj, 0x1bc, 0);
                    DS_FIELD_W(s32, obj, 0x194, 0x600);
                    DS_FIELD_W(u8, obj, 0x214, 8);
                }
            }
            break;
    }

    /* ldr r0, [obj, #0x21c] */
    {
        ds_ptr area = DS_FIELD_R(ds_ptr, obj, 0x21c);
        if (area != 0) {
            s32 flag;
            if (DS_FIELD_R(ds_ptr, obj, 0x3c) != 0) {
                flag = 1;
            } else {
                flag = 0;
            }
            if (flag != 0) {
                ds_ptr other = DS_FIELD_R(ds_ptr, obj, 0x3c);
                s32 t[3];
                ds_ptr dst_va;
                s32 z = DS_FIELD_R(s32, other, 0xc) - DS_FIELD_R(s32, area, 0xb8);
                s32 y = DS_FIELD_R(s32, other, 0x8) - DS_FIELD_R(s32, area, 0xb4);
                s32 x = DS_FIELD_R(s32, other, 0x4) - DS_FIELD_R(s32, area, 0xb0);
                t[0] = x;
                t[1] = y;
                t[2] = z;
                /* add r1, area, #0x60 ; cmp r1, sp+4 ; stmne r1,{x,y,z} */
                dst_va = area + 0x60;
                if (DS_PTR(s32, dst_va) != t) {
                    DS_FIELD_W(s32, area, 0x60, t[0]);
                    DS_FIELD_W(s32, area, 0x64, t[1]);
                    DS_FIELD_W(s32, area, 0x68, t[2]);
                }
            } else {
                ds_ptr src_va = obj + 0xb0;
                s32 flag2;
                if (DS_FIELD_R(s32, area, 0xb0) != DS_FIELD_R(s32, obj, 0xb0) ||
                    DS_FIELD_R(s32, area, 0xb4) != DS_FIELD_R(s32, obj, 0xb4) ||
                    DS_FIELD_R(s32, area, 0xb8) != DS_FIELD_R(s32, obj, 0xb8)) {
                    flag2 = 1;
                } else {
                    flag2 = 0;
                }
                if (flag2 != 0) {
                    ds_ptr dst2_va = area + 0xb0;
                    if (dst2_va != src_va) {
                        DS_FIELD_W(s32, area, 0xb0, DS_FIELD_R(s32, obj, 0xb0));
                        DS_FIELD_W(s32, area, 0xb4, DS_FIELD_R(s32, obj, 0xb4));
                        DS_FIELD_W(s32, area, 0xb8, DS_FIELD_R(s32, obj, 0xb8));
                    }
                    DS_FIELD_W(u8, area, 0xd1, 1);
                }
            }
        }
    }

    /* add r1, sp, #0x24 ; ldr r1, [r1] ; mov r0, r4 ; bl func_02012744 */
    func_02012744(obj, arg1);
}
