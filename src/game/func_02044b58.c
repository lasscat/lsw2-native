/* Converted from lsw2-cpp (func_02044b58) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_02044b58(ds_ptr arg0, s32 arg1, ds_ptr arg2, s8 arg3, s32 arg4) {
    DS_FIELD_W(ds_ptr, arg0, 0, DS_ADDR(data_020fdbc4));
    DS_FIELD_W(s32, arg0, 4, arg1);
    DS_FIELD_W(s8, arg0, 0xC, 0);
    DS_FIELD_W(s8, arg0, 0xD, 0);
    DS_FIELD_W(ds_ptr, arg0, 0, DS_ADDR(data_020fe288));
    DS_FIELD_W(s32, arg0, 0x18, (s32) DS_FIELD_R(s32, arg2, 0));
    DS_FIELD_W(s32, arg0, 0x1C, (s32) DS_FIELD_R(s32, arg2, 4));
    DS_FIELD_W(s32, arg0, 0x20, (s32) DS_FIELD_R(s32, arg2, 8));
    DS_FIELD_W(s8, arg0, 0x24, arg3);
    DS_FIELD_W(s8, arg0, 0x25, (s8) arg4);
}
