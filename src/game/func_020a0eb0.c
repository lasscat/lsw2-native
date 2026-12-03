/* Converted from lsw2-cpp (func_020a0eb0) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_020a0eb0(ds_ptr arg0, ds_ptr arg1) {
    DS_FIELD_W(s32, arg0, 0x304, (s32) DS_FIELD_R(s32, arg1, 0));
    DS_FIELD_W(s32, arg0, 0x308, (s32) DS_FIELD_R(s32, arg1, 4));
}
