/* Converted from lsw2-cpp (func_0207ca4c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_0207ca4c(ds_ptr arg0) {
    func_0206574c(arg0 + 0x70, 9, -1);
    DS_FIELD_W(s32, arg0, 0xA0, (s32) (DS_FIELD_R(s32, arg0, 0xA0) + 1));
    DS_FIELD_W(s32, arg0, 0xA0, func_02065be8(arg0 + 0x70, DS_FIELD_R(s32, arg0, 0xA0), 0x80, 0x38, game_text_decode_string(0x153), 1));
    func_0207d094(arg0, 0);
}
