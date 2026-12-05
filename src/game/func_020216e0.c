/* Converted from lsw2-cpp (func_020216e0) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

// Partial interface: unknown virtuals retain their observed vtable slots.
// Declarations only: the original vtable remains in the ROM data.
/* Lowered decl-only C++ vtable class Entity to DS_VCALL */

/* Four byte aggregate, passed by value. */
typedef struct {
    s32 v;} UnkVal;

/* Halfword flag pair at offset 0x14e of the object. */
typedef struct {
    u16 flag_a : 1;
    u16 flag_b : 1;} UnkFlags;

void func_020216e0(ds_ptr obj, s32 arg) {
    switch (DS_FIELD_R(u8, obj, 0x1bc)) {
        case 0:
            break;
        case 1: {
            u16 v = DS_FIELD_R(u16, obj, 0x212);
            if (v == 0x134) {
                func_02016664(obj);
                func_02016248(obj);
                DS_FIELD_W(u8, obj, 0x1bc, 3);
            } else if (v == 0x73 || v == 0xcc || v == 0xb3) {
                func_02016664(obj);
            } else {
                UnkFlags *flags = DS_FIELD_PTR(UnkFlags, obj, 0x14E);
                if (flags->flag_b == 1) {
                    if (v == 0xfc) {
                        DS_FIELD_R(u32, obj, 0x8) |= 2;
                    }
                    if (DS_FIELD_R(u16, obj, 0x212) == 0xb4) {
                        DS_FIELD_R(u16, obj, 0x210) |= 1;
                        DS_FIELD_W(u32, obj, 0x194, 0x800);
                        DS_FIELD_W(u8, obj, 0x1bc, 3);
                    } else {
                        DS_VCALL(obj, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), obj, 0x58, 0, 1, 0);
                        u16 w = DS_FIELD_R(u16, obj, 0x212);
                        if (w == 0xa9 || w == 0x8d || w == 0x141) {
                            DS_VCALL(obj, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), obj, 0x8c, 1, 1, 0);
                        }
                        DS_FIELD_W(u8, obj, 0x1bc, 3);
                        u16 z                       = DS_FIELD_R(u16, obj, 0x212);
                        if (z != 0x73 && z != 0xb3) {
                            func_02016664(obj);
                        }
                    }
                }
            }
            break;
        }
        case 2:
            break;
        case 3:
            break;
        case 4: {
            UnkFlags *flags = DS_FIELD_PTR(UnkFlags, obj, 0x14E);
            if (flags->flag_b == 1) {
                DS_FIELD_W(u8, obj, 0x1bc, 0);
                DS_VCALL(obj, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), obj, 0, 1, 1, 0);
            }
            break;
        }
        case 5: {
            UnkFlags *flags = DS_FIELD_PTR(UnkFlags, obj, 0x14E);
            if (flags->flag_b == 1) {
                DS_FIELD_R(u32, obj, 0x8) &= ~0x800;
                DS_FIELD_W(u8, obj, 0x1bc, 0);
                DS_VCALL(obj, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), obj, 0, 1, 1, 0);
            }
            break;
        }
    }
    func_02012744(obj, arg);
}
