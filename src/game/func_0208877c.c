/* Converted from lsw2-cpp (func_0208877c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

s32 func_0208877c(ds_ptr arg0) {
    if (DS_FIELD_R(u16, arg0, 0xC) != 0) {
        return 1;
    }
    return 0;
}
