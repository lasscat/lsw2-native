/* Converted from lsw2-cpp (func_02018610) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_02018610(ds_ptr arg0) {
    DS_FIELD_W(u16, arg0, 4, (u16) (DS_FIELD_R(u16, arg0, 4) + 1));
}
