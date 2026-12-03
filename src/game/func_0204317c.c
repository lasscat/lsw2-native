/* Converted from lsw2-cpp (func_0204317c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

s32 func_0204317c(ds_ptr arg0) {
    if ((arg0 != NULL) && ((s32) DS_FIELD_R(s16, arg0, 0x6B6) > 0)) {
        return 1;
    }
    return 0;
}
