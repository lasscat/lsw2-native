/* Converted from lsw2-cpp (func_0201f90c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

// Partial interface: unknown virtuals retain their observed vtable slots.
// Declarations only: the original vtable remains in the ROM data.
// Same hierarchy as the pilot class (slot 0x24 = action(int,int,int,int),
// slot 0x2c = interact(Entity *, int, int)) with the extra slots 0x30..0x40
// that this function dispatches through, so it is named separately here.
/* Lowered decl-only C++ vtable class Entity1F90C to DS_VCALL */

void func_0201f90c(ds_ptr obj) {
    u32 state = DS_FIELD_R(u16, obj, 0x212);
    switch (state) {
        case 0xc6:
            DS_VCALL(obj, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), obj, 0x8b, 0, 1, 0);
        // fallthrough
        case 0x1e:
        case 0x1f:
        case 0x92:
            DS_FIELD_W(u8, obj, 0x1bc, 1);
            DS_FIELD_R(u32, obj, 0x194) |= 0x200000;
            DS_VCALL(obj, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), obj, 0x59, 1, 1, 0);
            if (DS_FIELD_R(u16, obj, 0x212) == 0xc6) {
                DS_VCALL(obj, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), obj, 0x8c, 0, 1, 0);
            }
            return;
        case 0x20: {
            ds_ptr other = func_02017800(obj, 0);
            if (DS_FIELD_R(u16, other, 0x212) != 0x57) {
                return;
            }
            DS_VCALL(other, 0x40u, void (*)(ds_ptr), other);
            DS_VCALL(obj, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), obj, 0x56, 0, 1, 0);
            DS_FIELD_W(u8, obj, 0x1bc, 5);
            return;
        }
        case 0xdd:
            DS_VCALL(obj, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), obj, 0x56, 0, 1, 0);
            DS_FIELD_W(u8, obj, 0x1bc, 5);
            DS_FIELD_W(u32, obj, 0x194, 0);
            func_0201270c(obj);
            return;
        case 0xdc: {
            ds_ptr other = func_02017800(obj, 0);
            if (DS_FIELD_R(u16, other, 0x212) != 0xe3) {
                return;
            }
            DS_VCALL(obj, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), obj, 0x56, 0, 1, 0);
            DS_FIELD_W(u8, obj, 0x1bc, 2);
            return;
        }
    }
}
