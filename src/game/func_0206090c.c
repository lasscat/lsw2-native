/* Converted from lsw2-cpp (func_0206090c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_0206090c(ds_ptr arg0, s32 arg1) {
    DS_FIELD_W(u16, arg0, 2, (u16) (DS_FIELD_R(u16, arg0, 2) & ~0x3E00));
    DS_FIELD_W(u16, arg0, 2, (u16) (DS_FIELD_R(u16, arg0, 2) | (arg1 << 9)));
}
