/* Converted from lsw2-cpp (func_02065728) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_02065728(ds_ptr arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    DS_FIELD_W(s32, arg0, 0x1C, arg1);
    DS_FIELD_W(s32, arg0, 0x20, arg2);
    DS_FIELD_W(s32, arg0, 0x24, arg3);
    DS_FIELD_W(s32, arg0, 0x28, (s32) ((arg4 + 1) << 5));
    DS_FIELD_W(s32, arg0, 0x2C, arg4);
}
