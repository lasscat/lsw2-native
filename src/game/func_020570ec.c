/* Converted from lsw2-cpp (func_020570ec) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_020570ec(ds_ptr arg0, ds_ptr arg1) {
    s32 temp_r0;

    temp_r0 = DS_FIELD_R(s32, arg0, 4);
    if (DS_GLOBAL(s32, data_027e02a8) & 0x40) {
        func_0206763c(temp_r0 + 0x28, DS_FIELD_R(u8, arg1, 0));
        func_020675d8(DS_FIELD_R(s32, arg0, 4) + 0x28, DS_FIELD_R(u8, arg1, 1));
        return;
    }
    func_0206763c(temp_r0 + 0x28, DS_FIELD_R(u8, arg1, 2));
    func_020675d8(DS_FIELD_R(s32, arg0, 4) + 0x28, DS_FIELD_R(u8, arg1, 3));
}
