/* Converted from lsw2-cpp (func_02016b64) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_02016b64(ds_ptr arg0) {
    if (DS_FIELD_R(u16, arg0, 0x212) == 0x1A) {
        DS_FIELD_W(s32, arg0, 0x194, 0);
    }
}
