/* Converted from lsw2-cpp (func_0202c01c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_0202c01c(ds_ptr arg0, ds_ptr arg1) {
    u8 temp_r4;

    DS_FIELD_W(ds_ptr, arg0, 0x20, arg1);
    temp_r4                        = DS_FIELD_R(u8, arg1, 0x6BB);
    if (game_save_is_extra_enabled(DS_ADDR(data_02104d90), 2) != 0) {
        func_0202c498(arg0, 9U);
    } else {
        func_0202c498(arg0, DS_FIELD_R(u8, DS_ADDR(data_020ee898), (u32)temp_r4 * 4));
    }
    func_0202c440(arg0, DS_FIELD_R(u8, DS_ADDR(data_020ee89a), (u32)temp_r4 * 4));
    func_0202c500(arg0, DS_FIELD_R(u8, DS_ADDR(data_020ee899), (u32)temp_r4 * 4));
    if (DS_FIELD_R(u16, DS_FIELD_R(ds_ptr, arg0, 0x20), 0xC) != 2) {
        return;
    }
    func_0202bd80(arg0 + 0x28, 1);
}
