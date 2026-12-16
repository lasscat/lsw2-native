/* Converted from lsw2-cpp (func_0204a1d4) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

s32 func_0204a1d4(ds_ptr arg0, ds_ptr arg1, s32 arg2) {
    ds_ptr table;

    table = (ds_ptr)func_0207f478(DS_FIELD_R(u8, arg0, 0xB));

    switch (arg2) {
        case 0:
        case 1:
        case 6:
            break;
        case 4:
            if (DS_FIELD_R(s32, arg1, 0x6AC) == 0) {
                return 0;
            }
            break;
        case 3:
            if (DS_FIELD_R(u8, arg1, 0x6C3) == 0x28 || (DS_FIELD_R(u8, arg1, 0x6C4) & 4)) {
                return 0;
            }
            break;
        case 8: {
            s32 flags = DS_FIELD_R(s32, arg1, 0x6CC);
            if ((DS_FIELD_R(u16, arg1, 0xC) & 1) && func_0200ea7c(arg1) != 0) {
                return 1;
            }
            if (flags & 0x10) {
                DS_FIELD_W(u8, arg0, 9, 8);
            }
            return 1;
        }
        case 9: {
            s32 flags = DS_FIELD_R(s32, arg1, 0x6CC);
            if ((DS_FIELD_R(u16, arg1, 0xC) & 1) && func_0200ea7c(arg1) != 0) {
                return 1;
            }
            if (flags & 0x1) {
                DS_FIELD_W(u8, arg0, 9, 9);
            }
            return 1;
        }
        case 10: {
            s32 flags = DS_FIELD_R(s32, arg1, 0x6CC);
            if ((DS_FIELD_R(u16, arg1, 0xC) & 1) && func_0200ea7c(arg1) != 0) {
                return 1;
            }
            if (flags & 0x2) {
                DS_FIELD_W(u8, arg0, 9, 10);
            }
            return 1;
        }
        case 11: {
            s32 flags = DS_FIELD_R(s32, arg1, 0x6CC);
            if ((DS_FIELD_R(u16, arg1, 0xC) & 1) && func_0200ea7c(arg1) != 0) {
                return 1;
            }
            if (flags & 0x4) {
                DS_FIELD_W(u8, arg0, 9, 11);
            }
            return 1;
        }
        case 12: {
            s32 flags = DS_FIELD_R(s32, arg1, 0x6CC);
            if ((DS_FIELD_R(u16, arg1, 0xC) & 1) && func_0200ea7c(arg1) != 0) {
                return 1;
            }
            if (flags & 0x8) {
                DS_FIELD_W(u8, arg0, 9, 12);
            }
            return 1;
        }
        case 2:
            if (func_0208e190(arg1) == 1) {
                return 0;
            }
            break;
        case 5:
            game_party_find_switch_target(DS_ADDR(data_0210930c), DS_FIELD_R(u8, arg0, 0xC));
            return 1;
        case 7:
            if (DS_PTR(u8, DS_ADDR(data_020f6bab))[DS_FIELD_R(u8, arg1, 0x6C3) * 0x24] != 0 || (DS_FIELD_R(u8, arg1, 0x6C4) & 2)) {
                return 0;
            }
            break;
    }

    if (DS_FIELD_R(u8, table + ((u32)arg2 << 3), 3) >= DS_FIELD_R(u8, arg0, 9)) {
        DS_FIELD_W(u8, arg0, 9, arg2);
        return 1;
    }
    return 0;
}
