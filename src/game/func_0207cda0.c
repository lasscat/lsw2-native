/* Converted from lsw2-cpp (func_0207cda0) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_0207cda0(ds_ptr arg0) {
    func_0206574c(arg0 + 0x40, 6, -1);
    func_020661b4(arg0 + 0x40, func_020855a4(DS_ADDR(data_02104d94)));
    DS_FIELD_W(s32, arg0, 0xA0, func_02065be8(arg0 + 0x40, DS_FIELD_R(s32, arg0, 0xA0), 0xB4, 5, game_text_decode_string(0x157), 1));
}
