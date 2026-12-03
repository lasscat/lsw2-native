/* Converted from lsw2-cpp (func_020470d0) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_020470d0(ds_ptr arg0, s32 arg1) {
    if (arg1 != 0) {
        DS_FIELD_W(s32, DS_FIELD_R(ds_ptr, arg0, 4), 0x64, 0);
    }
}
