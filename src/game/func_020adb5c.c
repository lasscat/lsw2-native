/* Converted from lsw2-cpp (func_020adb5c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

s32 func_020adb5c(s32 arg0, ds_ptr arg1, s16 arg2) {
    func_020ad7a4(2);
    DS_FIELD_W(ds_ptr, DS_ADDR(data_0210b320), 0x34, DS_ADDR(func_020adca4));
    DS_FIELD_W(s16, DS_ADDR(data_0210b320), 6, arg2);
    DS_FIELD_W(s16, DS_ADDR(data_0210b320), 0x64, 0);
    DS_FIELD_W(s16, DS_ADDR(data_0210b320), 4, 0);
    DS_FIELD_W(u16, DS_ADDR(data_0210b320), 0x6C, (u16) DS_FIELD_R(u16, arg1, 4));
    DS_FIELD_W(u16, DS_ADDR(data_0210b320), 0x6A, (u16) DS_FIELD_R(u16, arg1, 2));
    DS_FIELD_W(u16, DS_ADDR(data_0210b320), 0x68, (u16) DS_FIELD_R(u16, arg1, 0));
    if (func_020ae63c() != 0) {
        return 1;
    }
    func_020ad7a4(9);
    return 0;
}
