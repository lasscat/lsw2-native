/* Converted from lsw2-cpp (func_0205eb6c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_0205eb6c(ds_ptr arg0, s32 arg1, s32 arg2) {
    game_state_clear_substate(arg0);
    DS_FIELD_W(s32, arg0, 0x24, arg1);
    if (arg2 != 0) {
        DS_FIELD_W(s32, arg0, 0x20, (s32) (DS_FIELD_R(s32, arg0, 0x20) | 2));
    }
}
