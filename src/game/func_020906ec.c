/* Converted from lsw2-cpp (func_020906ec) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

u8 func_020906ec(ds_ptr arg0, s32 arg1) {
    return func_02067b18(DS_FIELD_R(ds_ptr, DS_FIELD_R(ds_ptr, DS_FIELD_R(ds_ptr, arg0, 0x38C), 4), 0x34) + (u32)(arg1 * 8));
}
