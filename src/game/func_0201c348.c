/* Converted from lsw2-cpp (func_0201c348) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

// Partial interface: unknown virtuals retain their observed vtable slots.
// Declarations only: the original vtable remains in the ROM data.
/* Lowered decl-only C++ vtable classes C1c348Object and C1c348Other to DS_VCALL */

void func_0201c348(ds_ptr self, s32 arg1) {
    ds_ptr data_va = DS_ADDR(data_021044a4);
    if ((DS_FIELD_R(u8, data_va, 0) & 0x04u) != 0u) {
        DS_FIELD_W(s32, self, 0x8c, (s32)DS_FIELD_R(u16, data_va, 0x2a) << 12);
        DS_FIELD_W(s32, self, 0x90, (s32)DS_FIELD_R(u16, data_va, 0x2c) << 12);
        switch (DS_FIELD_R(s32, self, 0x94)) {
            case 1:
                DS_VCALL(self, 0x20u, void (*)(ds_ptr), self);
                break;
            case 0: {
                ds_ptr other = DS_FIELD_R(ds_ptr, self, 0x80);
                s32 x = DS_FIELD_R(s32, self, 0x8c);
                s32 y = DS_FIELD_R(s32, self, 0x90);
                if (DS_VCALL(other, 0x08u, s32 (*)(ds_ptr, ds_ptr, s32, s32), other, self, x, y) == 0) {
                    DS_FIELD_W(s32, self, 0x94, 2);
                } else {
                    DS_FIELD_W(s32, self, 0x84, DS_FIELD_R(s32, self, 0x8c));
                    DS_FIELD_W(s32, self, 0x88, DS_FIELD_R(s32, self, 0x90));
                    DS_VCALL(self, 0x1cu, void (*)(ds_ptr), self);
                    DS_FIELD_W(s32, self, 0x94, 1);
                }
                break;
            }
            case 2:
                break;
        }
    } else {
        if (DS_FIELD_R(s32, self, 0x94) == 1) {
            ds_ptr other;
            s32 x;
            s32 y;
            DS_VCALL(self, 0x24u, void (*)(ds_ptr), self);
            other = DS_FIELD_R(ds_ptr, self, 0x80);
            x = DS_FIELD_R(s32, self, 0x8c);
            y = DS_FIELD_R(s32, self, 0x90);
            if (DS_VCALL(other, 0x08u, s32 (*)(ds_ptr, ds_ptr, s32, s32), other, self, x, y) != 0) {
                DS_VCALL(self, 0x28u, void (*)(ds_ptr), self);
            }
        }
        DS_FIELD_W(s32, self, 0x94, 0);
    }
    func_0201ae44(self, arg1);
}
