/* Converted from lsw2-cpp (func_02067d20) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

s32 func_02067d20(ds_ptr arg0) {
    if (((s32) DS_FIELD_R(s32, arg0, 0) < 2) && ((s32) DS_FIELD_R(s32, arg0, 4) < 2)) {
        return 1;
    }
    return 0;
}
