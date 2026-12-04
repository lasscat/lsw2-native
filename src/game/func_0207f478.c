/* Converted from lsw2-cpp (func_0207f478) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

s32 func_0207f478(s32 arg0) {
    return DS_FIELD_R(s32, DS_ADDR(data_020f0030), (u32)arg0 * 4);
}
