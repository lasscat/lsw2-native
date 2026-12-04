/* Converted from lsw2-cpp (func_0205723c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_0205723c(void) {
    u8 idx = DS_FIELD_R(u8, DS_ADDR(data_021027f8), 0x2A);
    ds_ptr obj = DS_FIELD_R(ds_ptr, DS_ADDR(data_02109358), (u32)idx * 4u);
    DS_FIELD_W(s32, obj, 0x804, 0);
}
