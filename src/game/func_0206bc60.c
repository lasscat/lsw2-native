/* Converted from lsw2-cpp (func_0206bc60) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

s32 func_0206bc60(ds_ptr arg0) {
    if (((u32) (DS_FIELD_R(u16, arg0, 0x880) << 0x1F) >> 0x1F) == 0) {
        return 1;
    }
    return 0;
}
