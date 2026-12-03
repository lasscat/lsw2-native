/* Converted from lsw2-cpp (func_020385cc) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_020385cc(ds_ptr arg0, ds_ptr arg1, s32 arg2) {
    DS_FIELD_W(ds_ptr, arg0, 0, DS_ADDR(data_020fdbc4));
    DS_FIELD_W(ds_ptr, arg0, 4, arg1);
    DS_FIELD_W(s8, arg0, 0xC, 0);
    DS_FIELD_W(s8, arg0, 0xD, 0);
    DS_FIELD_W(ds_ptr, arg0, 0, DS_ADDR(data_020fe090));
    DS_FIELD_W(s32, arg0, 0x10, arg2);
    DS_FIELD_W(s32, arg0, 0x14, 0);
    DS_FIELD_W(s8, arg0, 0x19, 0);
    DS_FIELD_W(s8, arg0, 0x18, (s8) DS_FIELD_R(s16, arg1, 0x6B6));
}
