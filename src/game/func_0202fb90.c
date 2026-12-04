/* Converted from lsw2-cpp (func_0202fb90) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

s32 func_0202fb90(ds_ptr arg0, s32 arg1) {
    if (arg1 & DS_FIELD_R(u8, DS_ADDR(data_020fec75), (DS_FIELD_R(u8, DS_FIELD_R(ds_ptr, arg0, 4), 0x6BB) * 0xC))) {
        return 1;
    }
    return 0;
}
