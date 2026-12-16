/* Converted from lsw2-cpp (func_02004404) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_02004404(ds_ptr arg0, u32 arg1) {
    u32 item;

    if (game_save_is_extra_enabled(DS_ADDR(data_02104d90), 0xF) != 0) {
        switch (arg1) {
        case 0x11:
        case 0x12:
        case 0x13:
        case 0x14:
        case 0x16:
        case 0x17:
        case 0x18:
        case 0x19:
            arg1 = 0x15;
            break;
        }
    }
    DS_FIELD_W(u8, arg0, 0x6C3, arg1);
    item = 0x276;
    DS_FIELD_W(u8, arg0, 0x6C4, 2);
    if (arg1 != 0x28 && arg1 != 0x26 && arg1 != 0x27) {
        item = DS_FIELD_R(u16, DS_ADDR(data_020f6ba8), arg1 * 0x24);
    }
    if (item != 0x276) {
        func_0200c724(arg0, item, 5, 5);
        if (DS_FIELD_R(u8, DS_ADDR(data_020f6bab), arg1 * 0x24) == 0) {
            DS_FIELD_W(u8, arg0, 0x2A8, 1);
        }
        if (func_020047d4(arg0) != 0) {
            func_0200c724(arg0, item, 4, 4);
        }
        if (DS_FIELD_R(u16, arg0, 0xC) == 1) {
            func_02004acc(arg0);
        } else {
            func_02004b00(arg0);
        }
    } else {
        game_actor_clear_slot_flag((s32)arg0, 5);
        game_actor_clear_slot_flag((s32)arg0, 4);
    }
    if ((DS_FIELD_R(u16, DS_ADDR(data_020f6bc2), DS_FIELD_R(u8, arg0, 0x6C3) * 0x24) & 0x40) ||
        DS_FIELD_R(u16, arg0, 0x180) == 0xB) {
        DS_FIELD_W(u8, arg0, 0x6C4, 4);
        if (item != 0x276) {
            func_02004b00(arg0);
        }
    } else if (item == 0x276 && DS_FIELD_R(u8, arg0, 0x6C3) != 0x26 &&
               DS_FIELD_R(u8, arg0, 0x6C3) != 0x27) {
        DS_FIELD_R(u8, arg0, 0x6C4) |= 1;
    }
    if (arg1 == 0x14) {
        func_0200c724(arg0, 0x22D, 9, 4);
    }
}
