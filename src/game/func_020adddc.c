/* Converted from lsw2-cpp (func_020adddc) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_020adddc(s32 arg0, s32 arg1) {
    if (arg1 > 0) {
        DS_FIELD_W(s32, DS_ADDR(data_0210b320), 0x14, arg1);
    }
}
