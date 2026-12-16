/* Converted from lsw2-cpp (func_0206f200) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_0206f200(ds_ptr arg0) {
    s32 temp_r5;
    s32 temp_r5_2;

    func_02053c2c(arg0 + 0x84, 0, 0xD, 0x20, 4, 0);
    temp_r5 = DS_FIELD_R(s32, arg0, 0x8C);
    func_0206574c(arg0 + 0x54, 6, -1);
    if (DS_FIELD_R(u8, arg0, 0x90) == 1) {
        func_0206574c(arg0 + 0x54, 3, -2);
    } else {
        func_0206574c(arg0 + 0x54, 0, -2);
    }
    temp_r5_2 = func_02065be8(arg0 + 0x54, temp_r5, 0x40, 0x78, game_text_decode_string(0x56), 1);
    if (DS_FIELD_R(u8, arg0, 0x90) == 2) {
        func_0206574c(arg0 + 0x54, 3, -2);
    } else {
        func_0206574c(arg0 + 0x54, 0, -2);
    }
    func_02065be8(arg0 + 0x54, temp_r5_2, 0xC0, 0x78, game_text_decode_string(0x57), 1);
    func_0206574c(arg0 + 0x54, 0, -2);
}
