/* Converted from lsw2-cpp (func_020682c4) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x020682c4 (296 bytes).
 * Names and types are inferred from the binary.
 */
ds_ptr func_020682c4(ds_ptr arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, u8 arg6) {
    u32 temp_r2;

    DS_FIELD_W(ds_ptr, arg0, 0, DS_ADDR(data_020fe77c));
    DS_FIELD_W(s32, arg0, 4, arg1);
    DS_FIELD_W(s16, arg0, 8, 0);
    DS_FIELD_W(ds_ptr, arg0, 0, DS_ADDR(data_020fe790));
    func_0205e874(arg0 + 0xC, 0x20);
    DS_FIELD_W(s32, arg0, 0x14, arg3);
    DS_FIELD_W(s32, arg0, 0x18, arg2);
    DS_FIELD_W(s32, arg0, 0x1C, arg4);
    DS_FIELD_W(u32, arg0, 0x20, 0U);
    DS_FIELD_W(u32, arg0, 0x24, 0U);
    DS_FIELD_W(u32, arg0, 0x28, 0xCU);
    DS_FIELD_W(s32, arg0, 0x2C, 0);
    DS_FIELD_W(u8, arg0, 0x34, arg6);
    DS_FIELD_W(u8, arg0, 0x35, 0U);
    DS_FIELD_W(s8, arg0, 0x37, (s8) arg5);
    DS_FIELD_W(u8, arg0, 0x36, 0xFF);
    if (arg6 == 1) {
        DS_FIELD_W(u32, arg0, 0x24, 0xCU);
        DS_FIELD_W(u32, arg0, 0x28, 0xEU);
    }
    temp_r2 = DS_FIELD_R(u32, arg0, 0x24);
    if (((u32) DS_FIELD_R(s8, DS_ADDR(data_02104d90), 0x51) >= temp_r2) &&
        ((u32) DS_FIELD_R(s8, DS_ADDR(data_02104d90), 0x51) < (u32) DS_FIELD_R(u32, arg0, 0x28))) {
        DS_FIELD_W(u32, arg0, 0x20, (u32) DS_FIELD_R(s8, DS_ADDR(data_02104d90), 0x51));
    } else {
        DS_FIELD_W(u32, arg0, 0x20, temp_r2);
    }
    if (game_save_has_flag(DS_ADDR(data_02104d90), 0xA) == 0) {
        DS_FIELD_W(u8, arg0, 0x35, 1U);
    }
    func_0206846c(arg0);
    if (DS_FIELD_R(u8, arg0, 0x35) != 0) {
        DS_FIELD_W(s8, arg0, 0x30, 0x64);
        DS_FIELD_W(s8, arg0, 0x31, 0x64);
        DS_FIELD_W(s8, arg0, 0x32, 0x64);
        DS_FIELD_W(s8, arg0, 0x33, 0x64);
        func_020691b4(arg0, 1);
    }
    func_02068d74(arg0);
    func_020536a8(DS_FIELD_R(s32, arg0, 0x18), 1);
    return arg0;
}
