/* Converted from lsw2-cpp (func_020370ec) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_020370ec(ds_ptr arg0) {
    DS_FIELD_W(s16, arg0, 0, 0);
    DS_FIELD_W(s8, arg0, 0xD, 0);
    DS_FIELD_W(s8, arg0, 0xE, 0);
    DS_FIELD_W(s8, arg0, 0xF, 0);
    DS_FIELD_W(s8, arg0, 0xC, 0);
    DS_FIELD_W(s32, arg0, 0x14, 0);
    DS_FIELD_W(s8, arg0, 0x10, 0);
    DS_FIELD_W(s8, arg0, 4, 0);
    DS_FIELD_W(s32, arg0, 8, 0);
    DS_FIELD_W(u8, arg0, 5, (u8) DS_FIELD_R(u8, DS_ADDR(data_021027f8), 0x2A));
}
