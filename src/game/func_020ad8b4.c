/* Converted from lsw2-cpp (func_020ad8b4) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_020ad8b4(s32 arg0) {
    if (DS_FIELD_R(s32, DS_ADDR(data_0210b320), 0x20) != 9) {
        DS_FIELD_W(s32, DS_ADDR(data_0210b320), 0x30, arg0);
    }
}
