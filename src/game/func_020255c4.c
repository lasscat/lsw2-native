/* Converted from lsw2-cpp (func_020255c4) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

// Partial interface: unknown virtuals retain their observed vtable slots.
// Declarations only: the original vtable remains in the ROM data.
/* Lowered decl-only C++ vtable class Entity to DS_VCALL */

/* By-value argument kept in the register save area (variadic tail). */
typedef struct {
    s32 v;} UnkVal;

/* Halfword at offset 0x14e of the object; bit 1 is the flag tested here. */
typedef struct {
    u16 flag_a : 1;
    u16 flag_b : 1;} UnkFlags;

void func_020255c4(ds_ptr obj, s32 arg1, ...) {
    switch (DS_FIELD_R(u8, obj, 0x1bc)) {
        case 0:
            if (DS_FIELD_R(u16, obj, 0x212) == 0x161) {
                if (DS_FIELD_R(u8, obj, 0x214) == 7) {
                    DS_FIELD_W(u8, obj, 0x1bc, 1);
                    DS_FIELD_W(u16, obj, 0x1be, 0x3c);
                }
            }
            break;
        case 1:
            if (DS_FIELD_R(u16, obj, 0x212) == 0x161) {
                s16 v                        = DS_FIELD_R(s16, obj, 0x1be);
                DS_FIELD_W(s16, obj, 0x1be, v - 1);
                if (v == 0) {
                    DS_VCALL(obj, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), obj, 0x44, 0, 1, 1);
                    DS_FIELD_W(u8, obj, 0x1bc, 2);
                }
            }
            break;
        case 2:
            if (DS_FIELD_R(u16, obj, 0x212) == 0x161) {
                UnkFlags *flags = (UnkFlags *) (obj + 0x14e);
                if (flags->flag_b == 1) {
                    DS_VCALL(obj, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), obj, 0x52, 0, 1, 0);
                    DS_FIELD_W(u8, obj, 0x1bc, 0);
                    DS_FIELD_W(s32, obj, 0x194, 0x600);
                    DS_FIELD_W(u8, obj, 0x214, 8);
                }
            }
            break;
    }

    {
        void *area = DS_FIELD_R(ds_ptr, obj, 0x21c);
        if (area != 0) {
            s32 flag;
            if (DS_FIELD_R(ds_ptr, obj, 0x3c) != 0) {
                flag = 1;
            } else {
                flag = 0;
            }
            if (flag != 0) {
                void *other = DS_FIELD_R(ds_ptr, obj, 0x3c);
                s32 t[3];
                s32 *dst;
                s32 z = DS_FIELD_R(s32, other, 0xc) - DS_FIELD_R(s32, area, 0xb8);
                s32 y = DS_FIELD_R(s32, other, 8) - DS_FIELD_R(s32, area, 0xb4);
                s32 x = DS_FIELD_R(s32, other, 4) - DS_FIELD_R(s32, area, 0xb0);
                t[0]  = x;
                t[1]  = y;
                t[2]  = z;
                dst   = (s32 *) ((u8 *) DS_FIELD_R(ds_ptr, obj, 0x21c) + 0x60);
                if (dst != t) {
                    dst[0] = t[0];
                    dst[1] = t[1];
                    dst[2] = t[2];
                }
            } else {
                s32 *src = (s32 *) (obj + 0xb0);
                s32 flag2;
                if (DS_FIELD_R(s32, area, 0xb0) != src[0] || DS_FIELD_R(s32, area, 0xb4) != src[1] ||
                    DS_FIELD_R(s32, area, 0xb8) != src[2]) {
                    flag2 = 1;
                } else {
                    flag2 = 0;
                }
                if (flag2 != 0) {
                    if ((s32 *) ((u8 *) area + 0xb0) != src) {
                        DS_FIELD_W(s32, area, 0xb0, src[0]);
                        DS_FIELD_W(s32, area, 0xb4, src[1]);
                        DS_FIELD_W(s32, area, 0xb8, src[2]);
                    }
                    DS_FIELD_W(u8, area, 0xd1, 1);
                }
            }
        }
    }

    func_02012744(obj, arg1);
}
