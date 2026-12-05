/* Converted from lsw2-cpp (func_02015e04) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

// Partial interface: unknown virtuals retain their observed vtable slots.
// Declarations only: the original vtable remains in the ROM data.
/* Lowered decl-only C++ vtable class Entity to DS_VCALL */

void func_02015e04(ds_ptr self, ds_ptr other, s32 arg2, s32 idx) {
    int amount = DS_FIELD_R(u8, DS_ADDR(data_020f0214), (u32)idx * 2u);
    if (amount <= 0) {
        return;
    }
    if ((u16) (DS_FIELD_R(u16, self, 0x212) + 0xfeae) <= 1) {
        if (other != 0 && !(DS_FIELD_R(u16, other, 0xc) & 0x8004) && idx != 11) {
            return;
        }
    }
    if (DS_FIELD_R(u16, self, 0x212) == 0x87 || DS_FIELD_R(u16, self, 0x212) == 0x79) {
        if (other != 0 && !(DS_FIELD_R(u16, other, 0xc) & 0x8004)) {
            return;
        }
    }
    if (DS_FIELD_R(u16, self, 0x212) == 0x99 || DS_FIELD_R(u16, self, 0x212) == 0x9c ||
        DS_FIELD_R(u16, self, 0x212) == 0x149) {
        if (other != 0) {
            if (DS_FIELD_R(u16, other, 0xc) == 0x10) {
                if (DS_FIELD_R(u8, other, 0x1c3) != 7) {
                    return;
                }
            } else {
                return;
            }
        } else {
            return;
        }
    }
    if (DS_FIELD_R(u16, self, 0x212) == 0xa1) {
        return;
    }
    if (DS_FIELD_R(u16, self, 0x212) == 0x155 || DS_FIELD_R(u16, self, 0x212) == 0x156 ||
        DS_FIELD_R(u16, self, 0x212) == 0x133 || DS_FIELD_R(u16, self, 0x212) == 0xee ||
        DS_FIELD_R(u16, self, 0x212) == 0x86 || DS_FIELD_R(u16, self, 0x212) == 0xf3) {
        if (other != 0 && DS_FIELD_R(u16, other, 0xc) != 0x10) {
            return;
        }
    }
    if (DS_FIELD_R(u16, self, 0x212) == 0x9b && DS_FIELD_R(u8, self, 0x1c0) == 0) {
        if (other != 0 && DS_FIELD_R(u16, other, 0xc) == 4) {
            DS_FIELD_W(u8, self, 0x214, 0x19);
            DS_FIELD_W(u8, self, 0x1c0, 1);
            return;
        }
    }
    u32 mode = DS_FIELD_R(u32, self, 0x84);
    if (mode != 0x10 && mode != 0x3 && mode != 0xa) {
        return;
    }
    if (DS_FIELD_R(u16, self, 0x212) == 0xf3) {
        DS_FIELD_W(u16, self, 0x1be, 0x258);
        DS_VCALL(self, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), self, 0x8b, 1, 1, 0);
        DS_FIELD_W(u8, self, 0x1c0, 1);
        return;
    }
    if (DS_FIELD_R(u16, self, 0x212) == 0xf5) {
        DS_VCALL(self, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), self, 0x8b, 1, 1, 0);
        DS_FIELD_W(u8, self, 0x1c0, 1);
        return;
    }
    s8 cur = DS_FIELD_R(s8, self, 0x1c1);
    if (cur > 0) {
        DS_FIELD_W(u8, self, 0x1c1, cur - amount);
    }
    if (DS_FIELD_R(u16, self, 0x212) == 0x133) {
        DS_VCALL(self, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), self, DS_FIELD_R(u8, DS_ADDR(data_020f03ae), (u32)DS_FIELD_R(u16, self, 0x212u) * 16u) - DS_FIELD_R(s8, self, 0x1c1u) + 0x8a, 0, 1, 0);
    }
    if (DS_FIELD_R(s8, self, 0x1c1) > 0) {
        return;
    }
    DS_FIELD_W(u8, self, 0x214, 0x19);
    DS_FIELD_W(u8, self, 0x1c0, 1);
}
