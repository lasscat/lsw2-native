/* Converted from lsw2-cpp (func_0208559c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

s32 game_save_get_level_studs(ds_ptr arg0) {
    return DS_FIELD_R(s32, arg0, 8);
}
