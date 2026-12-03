/* Converted from lsw2-cpp (func_020aa76c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_020aa76c(ds_ptr arg0, ds_ptr arg1) {
    if (arg1 == (arg0 + 0x3CC)) {
        return;
    }
    DS_FIELD_W(s32, arg1, 0, (s32) DS_FIELD_R(s32, arg0, 0x3CC));
    DS_FIELD_W(s32, arg1, 4, (s32) DS_FIELD_R(s32, arg0, 0x3D0));
    DS_FIELD_W(s32, arg1, 8, (s32) DS_FIELD_R(s32, arg0, 0x3D4));
}
