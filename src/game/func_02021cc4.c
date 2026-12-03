/* Converted from lsw2-cpp (func_02021cc4) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

// Partial interface: unknown virtuals retain their observed vtable slots.
// Declarations only: the original vtable remains in the ROM data.
/* Lowered decl-only C++ vtable class Entity to DS_VCALL */

typedef struct UnkVal {
    s32 v;} UnkVal;

void func_02021cc4(ds_ptr obj, s32 arg) {
    switch (DS_FIELD_R(u8, obj, 0x1bc)) {
        case 0:
            break;
        case 1: {
            u32 flag = ((u32) DS_FIELD_R(u16, obj, 0x14e) << 30) >> 31;
            if (flag != 1) {
                break;
            }
            u16 v = DS_FIELD_R(u16, obj, 0x212);
            if (v == 0x81) {
                DS_VCALL(obj, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), obj, 0x58, 0, 1, 0);
                DS_FIELD_W(u8, obj, 0x1bc, 2);
            } else if (v == 0x82) {
                DS_VCALL(obj, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), obj, 0x58, 0, 1, 0);
                DS_FIELD_W(u8, obj, 0x1bc, 2);
            } else {
                DS_VCALL(obj, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), obj, 0x5c, 0, 1, 0);
                DS_FIELD_W(u8, obj, 0x1bc, 2);
            }
            break;
        }
        case 2: {
            u32 flag = ((u32) DS_FIELD_R(u16, obj, 0x14e) << 30) >> 31;
            if (flag != 1) {
                break;
            }
            u16 v = DS_FIELD_R(u16, obj, 0x212);
            if (v == 0x81) {
                break;
            } else if (v == 0x82) {
                DS_VCALL(obj, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), obj, 0x5a, 0, 1, 0);
                DS_FIELD_W(u8, obj, 0x1bc, 3);
            } else {
                DS_VCALL(obj, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), obj, 0x5c, 0, 1, 0);
            }
            break;
        }
        case 3: {
            u32 flag = ((u32) DS_FIELD_R(u16, obj, 0x14e) << 30) >> 31;
            if (flag != 1) {
                break;
            }
            u16 v = DS_FIELD_R(u16, obj, 0x212);
            if (v == 0x81) {
                break;
            } else if (v != 0x82) {
                break;
            }
            DS_VCALL(obj, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), obj, 0x5c, 0, 1, 0);
            DS_FIELD_W(u8, obj, 0x1bc, 4);
            break;
        }
        case 4:
            break;
        default:
            break;
    }
    func_02012744(obj, arg);
}
