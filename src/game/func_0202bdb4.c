/* Converted from lsw2-cpp (func_0202bdb4) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

ds_ptr func_0202bdb4(ds_ptr arg0, s32 arg1, s32 arg2) {
    DS_FIELD_W(ds_ptr, arg0, 0, DS_ADDR(data_020fdbc4));
    DS_FIELD_W(s32, arg0, 4, arg1);
    DS_FIELD_W(s8, arg0, 0xC, 0);
    DS_FIELD_W(s8, arg0, 0xD, 0);
    DS_FIELD_W(ds_ptr, arg0, 0, DS_ADDR(data_020fdbe8));
    DS_FIELD_W(s8, arg0, 0xF, 0);
    DS_FIELD_W(s8, arg0, 0xE, (s8) (arg2 - 0x42));
    return arg0;
}
