/* Converted from lsw2-cpp (func_02088754) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

s32 func_02088754(ds_ptr arg0) {
    DS_FIELD_W(u16, arg0, 0xC, (u16) (DS_FIELD_R(u16, arg0, 0xC) - 1));
    if (DS_FIELD_R(u16, arg0, 0xC) == 0) {
        return 1;
    }
    return 0;
}
