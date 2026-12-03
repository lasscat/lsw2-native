/* Converted from lsw2-cpp (func_020a6e98) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

s32 func_020a6e98(ds_ptr arg0, s32 arg1, s32 arg2) {
    if (DS_FIELD_R(u8, arg0, 0x241) == 0) {
        if ((arg1 == 0) || (arg2 == 0)) {
            return 0;
        }
        if ((arg1 == (func_02067b54(DS_FIELD_R(s32, arg0, 0x21C)) - 1)) ||
            (arg2 == (func_02067b54(DS_FIELD_R(s32, arg0, 0x21C)) - 1))) {
            return 0;
        }
    }
    return 1;
}
