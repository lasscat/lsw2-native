/* Converted from lsw2-cpp (func_020975f4) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

ds_ptr func_020975f4(ds_ptr arg0) {
    func_02096278(arg0);
    DS_FIELD_W(ds_ptr, arg0, 0, DS_ADDR(data_020ff8ec));
    DS_FIELD_W(s8, arg0, 0x2C, 0);
    DS_FIELD_W(s8, arg0, 0x2D, 0);
    DS_FIELD_W(s32, arg0, 0x30, 0);
    DS_FIELD_W(s32, arg0, 0x34, 0x80000000);
    DS_FIELD_W(s8, arg0, 0x38, 0);
    DS_FIELD_W(s8, arg0, 0x39, 0);
    DS_FIELD_W(s8, arg0, 0x3A, 0);
    DS_FIELD_W(s8, arg0, 0x1C, 5);
    return arg0;
}
