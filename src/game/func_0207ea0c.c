/* Converted from lsw2-cpp (func_0207ea0c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

// Partial interface: unknown virtuals retain their observed vtable slots.
// Declarations only: the original vtable remains in the ROM data.
typedef struct ActionFlags {
    unsigned short bit0 : 1;
    unsigned short bit1 : 1;
    unsigned short rest : 14;} ActionFlags;

typedef struct ActionTarget {
    ds_ptr vtable;
    u8 pad04[0x14A];
    ActionFlags flags;} ActionTarget;

typedef struct AnimTarget {
    u8 pad00[0x18];
    u8 field18;
    u8 field19;} AnimTarget;

typedef struct Anim7ea0c {
    u8 pad00[0x08];
    ds_ptr f8; // 0x08
    u8 pad0c[0x08];
    ds_ptr f14; // 0x14
    u8 pad18[0x04];
    u32 f1c;          // 0x1c
    u32 f20;          // 0x20
    u8 f24;           // 0x24
    u8 pad25[0x07];
    ds_ptr f2c; // 0x2c
    s32 f30;          // 0x30
    s32 f34;          // 0x34
    ds_ptr f38; // 0x38} Anim7ea0c;

s32 func_0207ea0c(ds_ptr self) {
    if (self->f38 == 0) {
        if (self->f30 < self->f34) {
            self->f30 = self->f30 + 1;
            if (self->f30 > 100) {
                self->f30 = 100;
            }
            func_02066118(self->f8, 2, 6, 30);
            func_02066118(self->f8, 2, 7, 30);
            func_020661b4(self->f8, self->f30);
            self->f2c = (void *) func_02065be8(self->f8, 240, 128, 48, func_02066708(0x155), 1);
            if (self->f30 < 100) {
                func_0201b318(DS_FIELD_R(ds_ptr, self->f14, 0x28), (u8) (self->f30 / 10));
            }
        }
        if (self->f34 == 100) {
            AnimTarget *tgt = DS_FIELD_R(ds_ptr, self->f14, 0x28);
            tgt->field18    = 3;
            tgt->field19    = 3;
        }
        if (self->f30 >= self->f34) {
            return 0;
        }
        return 1;
    }

    if (self->f38->flags.bit1 == 1) {
        if (self->f30 < self->f34) {
            self->f30 = self->f30 + 7;
            if (self->f30 >= 100) {
                self->f30 = 100;
            }
            func_02066118(self->f8, 2, 6, 30);
            func_02066118(self->f8, 2, 7, 30);
            func_020661b4(self->f8, self->f30);
            self->f2c = (void *) func_02065be8(self->f8, 240, 128, 48, func_02066708(0x155), 1);
            if (self->f30 < 100) {
                func_0201b318(DS_FIELD_R(ds_ptr, self->f14, 0x28), (u8) (self->f30 / 10));
            }
        }
        if (self->f34 == 100) {
            AnimTarget *tgt = DS_FIELD_R(ds_ptr, self->f14, 0x28);
            tgt->field18    = 3;
            tgt->field19    = 3;
        }
        if (self->f24 == 0) {
            self->f20 = self->f20 + 1;
            if (self->f20 < self->f1c) {
                DS_VCALL(self->f38, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), self->f38, self->f20 + 228, 0, 1, 0);
                DS_VCALL(self->f38, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), self->f38, self->f20 + 121, 0, 1, 0);
            } else {
                if (self->f20 == 15) {
                    if (func_0208c7e8(DS_ADDR(data_02104dc4)) != 0) {
                        if ((DS_GLOBAL(s32, data_027e02a8) & 0x40) == 0) {
                            goto doActions;
                        }
                    }
                    if (!((DS_GLOBAL(s32, data_027e02a8) & 0x40) && (((DS_ADDR(data_02106d90))[0x8D3]) != 0))) {
                        goto endActions;
                    }
                doActions:
                    DS_VCALL(self->f38, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), self->f38, 244, 0, 1, 0);
                    DS_VCALL(self->f38, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), self->f38, 137, 0, 1, 0);
                endActions:;
                }
                self->f24 = 1;
            }
        } else {
            return 0;
        }
    }
    return 1;
}
