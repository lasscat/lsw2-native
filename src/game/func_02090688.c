/* Converted from lsw2-cpp (func_02090688) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

s32 func_02090688(ds_ptr arg0, s32 arg1, s32 arg2) {
    return func_02067b0c(DS_FIELD_R(ds_ptr, DS_FIELD_R(ds_ptr, DS_FIELD_R(ds_ptr, arg0, 0x38C), 4), 0x34) + (u32)(arg1 * 8), arg2);
}
