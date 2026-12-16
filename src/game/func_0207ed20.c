/* Converted from lsw2-cpp (func_0207ed20) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_0207ed20(ds_ptr arg0, s32 arg1, s32 arg2) {
    func_02066118(DS_FIELD_R(s32, arg0, 8), 2, 0xA, 0x1E);
    func_02066118(DS_FIELD_R(s32, arg0, 8), 2, 0xB, 0x1E);
    DS_FIELD_W(s32, arg0, 0x30, arg1);
    DS_FIELD_W(s32, arg0, 0x34, arg2);
    func_020661b4(DS_FIELD_R(s32, arg0, 8), DS_FIELD_R(s32, arg0, 0x30));
    DS_FIELD_W(s32, arg0, 0x2C, func_02065be8(DS_FIELD_R(s32, arg0, 8), 0xF0, 0x80, 0x55, game_text_decode_string(0x157), 1));
    func_0207ee68(arg0);
}
