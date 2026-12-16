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
    ds_ptr f38; /* 0x38 */
} Anim7ea0c;

s32 func_0207ea0c(ds_ptr self) {
    s32 f8  = (s32) DS_FIELD_R(ds_ptr, self, 0x08);
    ds_ptr f14 = DS_FIELD_R(ds_ptr, self, 0x14);
    ds_ptr f38 = DS_FIELD_R(ds_ptr, self, 0x38);

    if (f38 == 0) {
        s32 f30 = DS_FIELD_R(s32, self, 0x30);
        s32 f34 = DS_FIELD_R(s32, self, 0x34);
        ds_ptr tgt;

        if (f30 < f34) {
            f30 = f30 + 1;
            DS_FIELD_W(s32, self, 0x30, f30);
            if (f30 > 100) {
                f30 = 100;
                DS_FIELD_W(s32, self, 0x30, f30);
            }
            func_02066118(f8, 2, 6, 30);
            func_02066118(f8, 2, 7, 30);
            func_020661b4(f8, f30);
            DS_FIELD_W(ds_ptr, self, 0x2c,
                       (ds_ptr) func_02065be8((ds_ptr) f8, 240, 128, 48,
                                              game_text_decode_string(0x155), 1));
            if (f30 < 100) {
                game_sprite_set_frame(DS_FIELD_R(ds_ptr, f14, 0x28), (u8) (f30 / 10));
            }
        }
        if (f34 == 100) {
            tgt = DS_FIELD_R(ds_ptr, f14, 0x28);
            DS_FIELD_W(u8, tgt, 0x18, 3u);
            DS_FIELD_W(u8, tgt, 0x19, 3u);
        }
        if (DS_FIELD_R(s32, self, 0x30) >= f34) {
            return 0;
        }
        return 1;
    }

    if (((DS_FIELD_R(u16, f38, 0x14e) >> 1) & 1u) == 1u) {
        s32 f30 = DS_FIELD_R(s32, self, 0x30);
        s32 f34 = DS_FIELD_R(s32, self, 0x34);
        ds_ptr tgt;

        if (f30 < f34) {
            f30 = f30 + 7;
            DS_FIELD_W(s32, self, 0x30, f30);
            if (f30 >= 100) {
                f30 = 100;
                DS_FIELD_W(s32, self, 0x30, f30);
            }
            func_02066118(f8, 2, 6, 30);
            func_02066118(f8, 2, 7, 30);
            func_020661b4(f8, f30);
            DS_FIELD_W(ds_ptr, self, 0x2c,
                       (ds_ptr) func_02065be8((ds_ptr) f8, 240, 128, 48,
                                              game_text_decode_string(0x155), 1));
            if (f30 < 100) {
                game_sprite_set_frame(DS_FIELD_R(ds_ptr, f14, 0x28), (u8) (f30 / 10));
            }
        }
        if (f34 == 100) {
            tgt = DS_FIELD_R(ds_ptr, f14, 0x28);
            DS_FIELD_W(u8, tgt, 0x18, 3u);
            DS_FIELD_W(u8, tgt, 0x19, 3u);
        }
        if (DS_FIELD_R(u8, self, 0x24) == 0) {
            u32 f20 = DS_FIELD_R(u32, self, 0x20) + 1u;
            u32 f1c = DS_FIELD_R(u32, self, 0x1c);
            DS_FIELD_W(u32, self, 0x20, f20);
            if (f20 < f1c) {
                DS_VCALL(f38, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), f38,
                         (s32) (f20 + 228u), 0, 1, 0);
                DS_VCALL(f38, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), f38,
                         (s32) (DS_FIELD_R(u32, self, 0x20) + 121u), 0, 1, 0);
            } else {
                if (f20 == 15u) {
                    if (func_0208c7e8(DS_ADDR(data_02104dc4)) != 0) {
                        if ((DS_GLOBAL(s32, data_027e02a8) & 0x40) == 0) {
                            goto doActions;
                        }
                    }
                    if (!((DS_GLOBAL(s32, data_027e02a8) & 0x40) &&
                          (DS_FIELD_R(u8, DS_ADDR(data_02106d90), 0x8d3) != 0))) {
                        goto endActions;
                    }
                doActions:
                    DS_VCALL(f38, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), f38,
                             (s32) 244, 0, 1, 0);
                    DS_VCALL(f38, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), f38,
                             137, 0, 1, 0);
                endActions:;
                }
                DS_FIELD_W(u8, self, 0x24, 1u);
            }
        } else {
            return 0;
        }
    }
    return 1;
}
