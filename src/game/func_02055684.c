/* Converted from lsw2-cpp (func_02055684) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

s32 func_02055684(ds_ptr arg0) {
    if ((s32) DS_FIELD_R(s32, arg0, 8) > (s32) DS_FIELD_R(s32, arg0, 0x14)) {
        return 1;
    }
    return 0;
}
