/* Converted from lsw2-cpp (func_020b01cc) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

u16 func_020b01cc(s32 arg0) {
    return DS_FIELD_R(u16, DS_FIELD_R(ds_ptr, DS_ADDR(data_021007ac), (u32)arg0 * 4), 0);
}
