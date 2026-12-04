/* Converted from lsw2-cpp (func_02053940) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

s32 func_02053940(ds_ptr arg0) {
    if (*DS_PTR(s32, DS_ADDR(data_02101b7c) + ((u32)DS_FIELD_R(s32, arg0, 0) << 5)) & (0x100 << DS_FIELD_R(s32, arg0, 4))) {
        return 1;
    }
    return 0;
}
