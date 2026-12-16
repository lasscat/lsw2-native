/* Converted from lsw2-cpp (func_0207edb0) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

s32 func_0207edb0(ds_ptr arg0) {
    s32 temp_r0;

    temp_r0 = func_0207ef78(arg0);
    if (temp_r0 == 0) {
        return 0;
    }
    DS_FIELD_W(s32, arg0, 0x30, (s32) (DS_FIELD_R(s32, arg0, 0x30) + temp_r0));
    func_02066118(DS_FIELD_R(s32, arg0, 8), 2, 0xA, 0x1E);
    func_02066118(DS_FIELD_R(s32, arg0, 8), 2, 0xB, 0x1E);
    func_02066118(DS_FIELD_R(s32, arg0, 8), 2, 0xC, 0x1E);
    func_020661b4(DS_FIELD_R(s32, arg0, 8), DS_FIELD_R(s32, arg0, 0x30));
    DS_FIELD_W(s32, arg0, 0x2C, func_02065be8(DS_FIELD_R(s32, arg0, 8), 0xF0, 0x80, 0x55, game_text_decode_string(0x157), 1));
    func_0207ee68(arg0);
    return 1;
}
