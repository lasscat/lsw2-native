/* Converted from lsw2-cpp (func_02093d4c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

s32 func_02093d4c(s32 arg0) {
    if (func_020871cc(DS_ADDR(data_02104d90)) == -1) {
        return 0;
    }
    return DS_FIELD_R(s32, (arg0 + ((1 - func_020871cc(DS_ADDR(data_02104d90))) * 4)), 0x4C);
}
