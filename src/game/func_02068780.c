/* Converted from lsw2-cpp (func_02068780) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

s32 func_02068780(ds_ptr self) {
    DS_UNUSED(self);
    if ((game_world_get_level_id(DS_ADDR(data_0210930c)) >= 9) && (game_world_get_level_id(DS_ADDR(data_0210930c)) <= 0xE)) {
        return 0;
    }
    return 1;
}
