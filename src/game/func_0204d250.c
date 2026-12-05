/* Converted from lsw2-cpp (func_0204d250) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_0204d250(ds_ptr arg0, s32 arg1, ...) {
    DS_FIELD_W(s32, arg0, 0x2c, arg1);
    DS_FIELD_W(s32, arg0, 0x14, arg1);
    DS_FIELD_W(s32, arg0, 0x1c, arg1);
    DS_FIELD_W(s32, arg0, 0x20,
               DS_FIELD_R(s32, arg0, 0x2c) + DS_FIELD_R(s32, arg0, 0x28));
}
