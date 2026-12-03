/* Converted from lsw2-cpp (func_020939ac) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_020939ac(ds_ptr arg0, s32 arg1, s32 arg2) {
    DS_FIELD_W(s32, arg0, 0x95C, FX_Div(arg1 << 0xC, 0x64000));
    if (arg2 == 0) {
        DS_FIELD_W(s32, arg0, 0x958, (s32) DS_FIELD_R(s32, arg0, 0x95C));
        DS_FIELD_W(s32, arg0, 0x960, 0);
        return;
    }
    DS_FIELD_W(s32, arg0, 0x960, FX_Div(DS_FIELD_R(s32, arg0, 0x95C) - DS_FIELD_R(s32, arg0, 0x958), arg2 << 0xC));
}
