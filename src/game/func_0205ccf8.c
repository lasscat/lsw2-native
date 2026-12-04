/* Converted from lsw2-cpp (func_0205ccf8) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

s32 func_0205ccf8(ds_ptr arg0) {
    u32 c;
    DS_FIELD_W(u32, DS_ADDR(data_020fe5c8), 4, (u32) arg0);
    c                                   = DS_FIELD_R(u32, arg0, 0);
    DS_FIELD_W(u32, DS_ADDR(data_020fe5c8), 8, (u32) (arg0 + 4));
    DS_FIELD_W(u32, DS_ADDR(data_020fe5c8), 0, (u32) (arg0 + c));
    return 0;
}
