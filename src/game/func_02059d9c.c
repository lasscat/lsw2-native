/* Converted from lsw2-cpp (func_02059d9c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_02059d9c(s32 arg0, s32 arg1) {
    u8 temp_r1;
    u8 temp_r2;

    if (DS_FIELD_R(u8, DS_ADDR(data_02108d90), 0x43C) != 0) {
        temp_r2 = DS_FIELD_R(u8, arg1, 0);
        if (temp_r2 != 0) {
            func_020675d8(DS_FIELD_R(s32, DS_FIELD_R(ds_ptr, DS_FIELD_R(ds_ptr, DS_ADDR(data_0210930c), 0x68), 0x38C), 4) + 0x28,
                          (s32) temp_r2);
            return;
        }
    }
    if (DS_FIELD_R(u8, DS_ADDR(data_02108d90), 0x43C) != 0) {
        return;
    }
    temp_r1 = DS_FIELD_R(u8, arg1, 1);
    if (temp_r1 == 0) {
        return;
    }
    func_020675d8(DS_FIELD_R(s32, DS_FIELD_R(ds_ptr, DS_FIELD_R(ds_ptr, DS_ADDR(data_0210930c), 0x68), 0x38C), 4) + 0x28,
                  (s32) temp_r1);
}
