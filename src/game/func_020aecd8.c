/* Converted from lsw2-cpp (func_020aecd8) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

s32 func_020aecd8(void) {
    DS_FIELD_W(s32, DS_ADDR(data_0210b320), 0x48, 0x26);
    if (DS_FIELD_R(s32, DS_ADDR(data_0210b320), 0x20) == 6) {
        return 1;
    }
    return 0;
}
