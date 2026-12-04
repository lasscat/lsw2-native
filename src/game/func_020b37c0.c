/* Converted from lsw2-cpp (func_020b37c0) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_020b37c0(ds_ptr arg0, u32 arg1) {
    switch (arg1) {
        case 0:
            DS_FIELD_W(u8, arg0, 0x12, DS_FIELD_R(u8, DS_ADDR(data_020f02bc) + ((u32) DS_FIELD_R(u8, arg0, 0) << 3), 0));
            DS_FIELD_W(u8, arg0, 0x15, DS_FIELD_R(u8, DS_ADDR(data_020f02bd) + ((u32) DS_FIELD_R(u8, arg0, 0) << 3), 0));
            DS_FIELD_W(u8, arg0, 0x14, 1);
            DS_FIELD_W(u8, arg0, 0x13, 0);
            break;
        case 3:
            DS_FIELD_W(u8, arg0, 0x12, DS_FIELD_R(u8, DS_ADDR(data_020f02be) + ((u32) DS_FIELD_R(u8, arg0, 0) << 3), 0));
            DS_FIELD_W(u8, arg0, 0x15, DS_FIELD_R(u8, DS_ADDR(data_020f02bf) + ((u32) DS_FIELD_R(u8, arg0, 0) << 3), 0));
            DS_FIELD_W(u8, arg0, 0x14, 0xa);
            if (DS_FIELD_R(u8, DS_ADDR(data_020f02be) + ((u32) DS_FIELD_R(u8, arg0, 0) << 3), 0) !=
                DS_FIELD_R(u8, DS_ADDR(data_020f02bc) + ((u32) DS_FIELD_R(u8, arg0, 0) << 3), 0)) {
                DS_FIELD_W(u8, arg0, 0x13, 1);
            }
            break;
        case 4:
            DS_FIELD_W(u8, arg0, 0x12, DS_FIELD_R(u8, DS_ADDR(data_020f02c0) + ((u32) DS_FIELD_R(u8, arg0, 0) << 3), 0));
            DS_FIELD_W(u8, arg0, 0x15, DS_FIELD_R(u8, DS_ADDR(data_020f02c1) + ((u32) DS_FIELD_R(u8, arg0, 0) << 3), 0));
            DS_FIELD_W(u8, arg0, 0x14, 0xa);
            if (DS_FIELD_R(u8, DS_ADDR(data_020f02c0) + ((u32) DS_FIELD_R(u8, arg0, 0) << 3), 0) !=
                DS_FIELD_R(u8, DS_ADDR(data_020f02bc) + ((u32) DS_FIELD_R(u8, arg0, 0) << 3), 0)) {
                DS_FIELD_W(u8, arg0, 0x13, 1);
            }
            break;
        case 1:
            DS_FIELD_W(u8, arg0, 0x12, DS_FIELD_R(u8, arg0, 0x3a));
            DS_FIELD_W(u8, arg0, 0x15, DS_FIELD_R(u8, arg0, 0x3c));
            DS_FIELD_W(u8, arg0, 0x14, 1);
            DS_FIELD_W(u8, arg0, 0x13, 0);
            break;
        case 2:
            DS_FIELD_W(u8, arg0, 0x12, DS_FIELD_R(u8, arg0, 0x3b));
            DS_FIELD_W(u8, arg0, 0x15, DS_FIELD_R(u8, arg0, 0x3d));
            DS_FIELD_W(u8, arg0, 0x14, 1);
            DS_FIELD_W(u8, arg0, 0x13, 0);
            break;
        case 5:
            DS_FIELD_W(u8, arg0, 0x12, DS_FIELD_R(u8, DS_ADDR(data_020f02c2) + ((u32) DS_FIELD_R(u8, arg0, 0) << 3), 0));
            DS_FIELD_W(u8, arg0, 0x15, DS_FIELD_R(u8, DS_ADDR(data_020f02c3) + ((u32) DS_FIELD_R(u8, arg0, 0) << 3), 0));
            DS_FIELD_W(u8, arg0, 0x14, 1);
            if (DS_FIELD_R(u8, DS_ADDR(data_020f02c0) + ((u32) DS_FIELD_R(u8, arg0, 0) << 3), 0) !=
                DS_FIELD_R(u8, DS_ADDR(data_020f02bc) + ((u32) DS_FIELD_R(u8, arg0, 0) << 3), 0)) {
                DS_FIELD_W(u8, arg0, 0x13, 1);
            }
            break;
        case 6:
            DS_FIELD_W(u8, arg0, 0x12, DS_FIELD_R(u8, arg0, 0x40));
            DS_FIELD_W(u8, arg0, 0x15, 1);
            DS_FIELD_W(u8, arg0, 0x14, 1);
            if (DS_FIELD_R(u8, arg0, 0x12) != 0x1du) {
                DS_FIELD_W(u8, arg0, 0x13, 1);
            } else {
                DS_FIELD_W(u8, arg0, 0x13, 0);
                DS_FIELD_W(u8, arg0, 0x16, 0);
                func_020b9204();
            }
            break;
    }
}
