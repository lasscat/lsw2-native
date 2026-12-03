/* Converted from lsw2-cpp (func_02062718) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

ds_ptr func_02062718(ds_ptr arg0) {
    DS_FIELD_W(ds_ptr, arg0, 0, DS_ADDR(data_020fe71c));
    func_02062868(DS_ADDR(data_021042d4), arg0, DS_FIELD_R(u8, arg0, 5));
    return arg0;
}
