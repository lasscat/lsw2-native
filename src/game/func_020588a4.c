/* Converted from lsw2-cpp (func_020588a4) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_020588a4(ds_ptr arg0, ds_ptr arg1) {
    if (func_02062b3c(DS_FIELD_R(u8, arg1, 0)) != 0) {
        func_0206763c(DS_FIELD_R(s32, arg0, 4) + 0x28, DS_FIELD_R(u8, arg1, 2));
        func_020675d8(DS_FIELD_R(s32, arg0, 4) + 0x28, DS_FIELD_R(u8, arg1, 1));
        return;
    }
    func_0206763c(DS_FIELD_R(s32, arg0, 4) + 0x28, DS_FIELD_R(u8, arg1, 4));
    func_020675d8(DS_FIELD_R(s32, arg0, 4) + 0x28, DS_FIELD_R(u8, arg1, 3));
}
