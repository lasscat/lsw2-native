/* Converted from lsw2-cpp (func_0207300c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

s32 func_0207300c(void) {
    if ((DS_FIELD_R(s32, DS_ADDR(data_020feb88), 0) != -1) && (DS_FIELD_R(s32, DS_ADDR(data_020feb88), 4) != -1)) {
        return 1;
    }
    return 0;
}
