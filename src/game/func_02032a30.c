/* Converted from lsw2-cpp (func_02032a30) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_02032a30(ds_ptr arg0, s32 arg1, s32 arg2, s16 arg3, u16 arg4, u8 arg5) {
    DS_FIELD_W(ds_ptr, arg0, 0, DS_ADDR(data_020fdbc4));
    DS_FIELD_W(s32, arg0, 4, arg1);
    DS_FIELD_W(s8, arg0, 0xC, 0);
    DS_FIELD_W(s8, arg0, 0xD, 0);
    DS_FIELD_W(ds_ptr, arg0, 0, DS_ADDR(data_020fde38));
    DS_FIELD_W(s32, arg0, 0x10, arg2);
    DS_FIELD_W(u16, arg0, 0x14, arg4);
    DS_FIELD_W(s16, arg0, 0x16, arg3);
    DS_FIELD_W(u8, arg0, 0x18, arg5);
}
