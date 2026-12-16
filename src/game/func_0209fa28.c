/* Converted from lsw2-cpp (func_0209fa28) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct {
    s32 v;} UnkVal;

typedef struct {
    u16 f00 : 4;
    u16 f04 : 1;
    u16 f05 : 11;} Bits;

s32 func_0209fa28(ds_ptr self, s32 type, u32 val, ds_ptr other) {
    UnkVal u;
    UnkVal u12;
    UnkVal u13;

    switch (type) {
        case 0:
            DS_FIELD_R(u16, self, 0x7a) &= ~1;
            DS_FIELD_R(u16, self, 0x7a) |= 2;
            break;
        case 1:
            u.v = val << 12;
            func_0209f948(self, u.v);
            return 1;
        case 2:
            if (val < 0xc9) {
                func_020b95bc(val, other);
            }
            break;
        case 3:
            if (val < 0xc9) {
                game_audio_play_sfx(val, 0);
            }
            break;
        case 4:
        case 5:
            break;
        case 6:
            if (DS_FIELD_R(u16, other, 0xc) & 3) {
                func_02005654(other, val);
            }
            break;
        case 7:
            DS_FIELD_R(u16, self, 0xb2) |= 4;
            break;
        case 8:
            DS_FIELD_R(u16, self, 0xb2) &= ~4;
            break;
        case 9:
            DS_FIELD_R(u16, self, 0xb2) |= 8;
            break;
        case 10:
            DS_FIELD_R(u16, self, 0xb2) |= 0x100;
            break;
        case 11:
            DS_FIELD_R(u16, self, 0xb2) &= ~0x100;
            break;
        case 12:
            u12.v = val << 12;
            func_0209f948(self, u12.v);
            return 1;
        case 13:
            if ((DS_FIELD_R(u16, self, 0xb2) & 0x10) == 0) {
                u13.v = val << 12;
                func_0209f948(self, u13.v);
                return 1;
            }
            break;
        case 14:
            DS_FIELD_R(u16, self, 0xb2) |= 0x10;
            break;
        case 15:
            DS_FIELD_R(u16, self, 0xb2) |= 0x20;
            break;
        case 16:
            DS_FIELD_R(u16, self, 0xb2) |= 0x40;
            break;
        case 17:
            DS_FIELD_R(u16, self, 0x7a) |= 2;
            break;
        case 18:
            break;
        case 19:
            if (DS_FIELD_R(u8, self, 0xb0) == 0xff) {
                DS_FIELD_W(u8, self, 0xb0, (u8) val);
            }
            break;
        case 20: {
            u8 b = DS_FIELD_R(u8, self, 0xb0);
            if (b != 0 && b != 0xff) {
                u8 nb                       = b - 1;
                DS_FIELD_W(u8, self, 0xb0, nb);
                u13.v                       = val << 12;
                func_0209f948(self, u13.v);
                return 1;
            }
            break;
        }
        case 21:
            func_0200c848(other, (u8) val);
            if (val - 4 <= 1) {
                if (func_020047d4(other) != 0) {
                    func_0200c848(other, 4);
                    func_0200c848(other, 5);
                }
            }
            break;
        case 22:
            game_actor_clear_slot_flag(other, (u8) val);
            if (val - 4 <= 1) {
                if (func_020047d4(other) != 0) {
                    game_actor_clear_slot_flag(other, 4);
                    game_actor_clear_slot_flag(other, 5);
                }
            }
            break;
        case 23:
            break;
        case 24: {
            u8 idx;
            if (func_02004b68(other, 0xb, val, 2) == 0) {
                idx = DS_FIELD_R(u8, DS_ADDR(data_020f6bac),
                                 (u32) DS_FIELD_R(u8, other, 0x6c3) * 0x24u);
                func_02005854(other, (s32) idx, 0, val, 0);
            }
            break;
        }
        case 25:
            func_02005698(other);
            break;
        case 26:
            func_02004b68(other, 9, 0, 3);
            break;
        case 27:
            func_02004b68(other, 0xa, 0, 3);
            break;
        case 28:
            func_020a95d4(game_camera_get(), 2, val);
            break;
    }
    return 0;
}
