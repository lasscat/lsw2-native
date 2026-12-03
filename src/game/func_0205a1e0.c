/* Converted from lsw2-cpp (func_0205a1e0) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

s32 func_0205a1e0(ds_ptr arg0, s32 arg1, s32 arg2) {
    return (arg2 * ((s32) DS_FIELD_R(u16, arg0, 4) >> 1)) + (arg1 >> 1);
}
