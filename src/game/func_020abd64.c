/* Converted from lsw2-cpp (func_020abd64) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

s32 func_020abd64(ds_ptr arg0, s32 arg1) {
    if ((DS_FIELD_R(s32, arg0, 0x10) == func_0201c828(arg1)) && (func_0201c7b4(arg1, arg0 + 0x14) != 0)) {
        return 1;
    }
    return 0;
}
