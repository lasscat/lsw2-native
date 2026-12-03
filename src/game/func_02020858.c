/* Converted from lsw2-cpp (func_02020858) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

// Partial interface: unknown virtuals retain their observed vtable slots.
// Declarations only: the original vtable remains in the ROM data.
/* Lowered decl-only C++ vtable class Entity to DS_VCALL */

typedef struct UnkVal {
    s32 v;} UnkVal;

void func_02020858(ds_ptr obj, s32 arg) {
    switch (DS_FIELD_R(u8, obj, 0x1bc)) {
        case 0:
            break;
        case 1: {
            u16 v = DS_FIELD_R(u16, obj, 0x212);
            if (v == 0x139 || v == 0xec || v == 0xf9 || v == 0x12c || v == 0x12d || v == 0x12e || v == 0x160) {
                if (v == 0xf9) {
                    func_02016664(obj);
                }
                DS_FIELD_R(u32, obj, 0x8) |= 2;
            } else {
                u32 flag = ((u32) DS_FIELD_R(u16, obj, 0x14e) << 30) >> 31;
                if (flag != 1) {
                    break;
                }
                u8 st                       = 3;
                DS_FIELD_W(u8, obj, 0x1bc, st);
                if (DS_FIELD_R(u16, obj, 0x212) == st + 0x140) {
                    DS_VCALL(obj, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), obj, 0x58, 0, 1, 0);
                    DS_FIELD_W(u8, obj, 0x1bc, 2);
                } else {
                    DS_FIELD_R(u32, obj, 0x8) |= 2;
                }
            }
            break;
        }
        case 2: {
            u16 v = DS_FIELD_R(u16, obj, 0x212);
            if (v != 0x143) {
                break;
            }
            u32 flag = ((u32) DS_FIELD_R(u16, obj, 0x14e) << 30) >> 31;
            if (flag != 1) {
                break;
            }
            DS_VCALL(obj, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), obj, 0, 0, 1, 0);
            DS_FIELD_W(u8, obj, 0x1bc, 0);
            break;
        }
        case 3:
            break;
        case 4: {
            u32 flag = ((u32) DS_FIELD_R(u16, obj, 0x14e) << 30) >> 31;
            if (flag != 1) {
                break;
            }
            DS_VCALL(obj, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), obj, 0, 1, 1, 0);
            DS_FIELD_W(u8, obj, 0x1bc, 0);
            break;
        }
        default:
            break;
    }
    func_02010384(obj, arg);
}
