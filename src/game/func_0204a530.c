/* Converted from lsw2-cpp (func_0204a530) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

s32 func_0204a530(ds_ptr arg0) {
    if (DS_FIELD_R(u8, arg0, 9) != 0) {
        return 1;
    }
    return 0;
}
