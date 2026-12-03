/* Converted from lsw2-cpp (func_0201c348) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

// Partial interface: unknown virtuals retain their observed vtable slots.
// Declarations only: the original vtable remains in the ROM data.
class C1c348Object;

/* Lowered decl-only C++ vtable class C1c348Other to DS_VCALL */

typedef struct C1c348Object {
    ds_ptr vtable;
    u8 pad[0x7c];
    ds_ptr other;
    s32 f84;
    s32 f88;
    s32 f8c;
    s32 f90;
    s32 f94;} C1c348Object;

// 4-byte value passed by value.
typedef struct C1c348Val {
    s32 v;} C1c348Val;

typedef struct C1c348Data {
    u8 b0 : 1;
    u8 b1 : 1;
    u8 b2 : 1;
    u8 b3 : 1;
    u8 b4 : 1;
    u8 b5 : 1;
    u8 b6 : 1;
    u8 b7 : 1;
    u8 pad[0x29];
    u16 f2a;
    u16 f2c;} C1c348Data;

void func_0201c348(ds_ptr self, s32 arg1) {
    if (DS_GLOBAL(C1c348Data, data_021044a4).b2) {
        self->f8c = DS_GLOBAL(C1c348Data, data_021044a4).f2a << 12;
        self->f90 = DS_GLOBAL(C1c348Data, data_021044a4).f2c << 12;
        switch (self->f94) {
            case 1:
                DS_VCALL(self, 0x20u, void (*)(ds_ptr), self);
                break;
            case 0:
                if (self->other->unknown08(self, self->f8c, self->f90) == 0) {
                    self->f94 = 2;
                } else {
                    self->f84 = self->f8c;
                    self->f88 = self->f90;
                    DS_VCALL(self, 0x1cu, void (*)(ds_ptr), self);
                    self->f94 = 1;
                }
                break;
            case 2:
                break;
        }
    } else {
        if (self->f94 == 1) {
            DS_VCALL(self, 0x24u, void (*)(ds_ptr), self);
            if (self->other->unknown08(self, self->f8c, self->f90) != 0) {
                DS_VCALL(self, 0x28u, void (*)(ds_ptr), self);
            }
        }
        self->f94 = 0;
    }
    func_0201ae44(self, arg1);
}
