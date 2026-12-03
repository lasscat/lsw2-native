/* Converted from lsw2-cpp (func_020626d8) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

ds_ptr func_020626d8(ds_ptr arg0, s8 arg1) {
    DS_FIELD_W(ds_ptr, arg0, 0, DS_ADDR(data_020fe71c));
    DS_FIELD_W(s8, arg0, 4, 1);
    DS_FIELD_W(s8, arg0, 5, arg1);
    func_02062814(DS_ADDR(data_021042d4), arg0, 0, arg1);
    return arg0;
}
