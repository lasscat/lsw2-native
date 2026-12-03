/* Converted from lsw2-cpp (func_02090718) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

s32 func_02090718(ds_ptr arg0, s32 arg1) {
    return (arg1 * 0xC) + DS_FIELD_R(s32, DS_FIELD_R(ds_ptr, DS_FIELD_R(ds_ptr, arg0, 0x38C), 4), 0x3C);
}
