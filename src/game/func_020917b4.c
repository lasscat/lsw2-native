/* Converted from lsw2-cpp (func_020917b4) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

u8 game_world_get_level_id(ds_ptr arg0) {
    ds_ptr temp_r0;

    temp_r0 = DS_FIELD_R(ds_ptr, arg0, 0x68);
    if (temp_r0 != 0) {
        return DS_FIELD_R(u8, temp_r0, 0x479);
    }
    return 0x4AU;
}
