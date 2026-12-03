/* Converted from lsw2-cpp (func_02064f90) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_02064f90(ds_ptr arg0) {
    DS_FIELD_W(u8, arg0, 0xD, (u8) (DS_FIELD_R(u8, arg0, 0xD) + 1));
}
