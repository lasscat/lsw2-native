/* Converted from lsw2-cpp (func_02057084) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_02057084(ds_ptr arg0, ds_ptr arg1) {
    if (game_save_has_flag(DS_ADDR(data_02104d90), DS_FIELD_R(u16, arg1, 0)) != 0) {
        func_0206763c(DS_FIELD_R(s32, arg0, 4) + 0x28, DS_FIELD_R(u8, arg1, 2));
        func_020675d8(DS_FIELD_R(s32, arg0, 4) + 0x28, DS_FIELD_R(u8, arg1, 3));
        return;
    }
    func_0206763c(DS_FIELD_R(s32, arg0, 4) + 0x28, DS_FIELD_R(u8, arg1, 4));
    func_020675d8(DS_FIELD_R(s32, arg0, 4) + 0x28, DS_FIELD_R(u8, arg1, 5));
}
