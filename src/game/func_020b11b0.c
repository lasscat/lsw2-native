/* Converted from lsw2-cpp (func_020b11b0) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_020b11b0(s32 arg0) {
    if ((DS_FIELD_R(u8, arg0, 6) == 0) && (DS_FIELD_R(u8, arg0, 7) == 0) && (DS_FIELD_R(u8, arg0, 8) == 0)) {
        return;
    }
    DS_FIELD_W(u8, arg0, 6, 0U);
    DS_FIELD_W(u8, arg0, 7, 0U);
    DS_FIELD_W(u8, arg0, 8, 0U);
    DS_FIELD_W(s8, arg0, 0xD, 0);
    game_save_set_flag(DS_ADDR(data_02104d90), 0xB, 0);
}
