/* Converted from lsw2-cpp (func_020bd940) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

ds_ptr func_020bd940(ds_ptr arg0, ds_ptr arg1) {
    DS_FIELD_W(u8, arg0, 4, DS_FIELD_R(u8, arg1, 0));
    DS_FIELD_W(u8, arg0, 6, DS_FIELD_R(u8, arg1, 1));
    DS_FIELD_W(u8, arg0, 7, DS_FIELD_R(u8, arg1, 2));
    DS_FIELD_R(u8, arg0, 7) |= DS_FIELD_R(u8, arg1, 3) << 1;
    DS_FIELD_R(u8, arg0, 7) |= DS_FIELD_R(u8, arg1, 4) << 2;
    DS_FIELD_R(u8, arg0, 7) |= DS_FIELD_R(u8, arg1, 5) << 3;
    return arg1 + 6;
}
