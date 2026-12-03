/* Converted from lsw2-cpp (func_02062694) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

ds_ptr func_02062694(ds_ptr arg0, s32 arg1, s8 arg2) {
    DS_FIELD_W(ds_ptr, arg0, 0, DS_ADDR(data_020fe71c));
    DS_FIELD_W(s8, arg0, 4, 1);
    DS_FIELD_W(s8, arg0, 5, arg2);
    func_02062814(DS_ADDR(data_021042d4), arg0, arg1, arg2);
    return arg0;
}
