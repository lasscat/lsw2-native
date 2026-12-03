/* Converted from lsw2-cpp (func_020acae8) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

ds_ptr func_020acae8(ds_ptr arg0) {
    DS_FIELD_W(ds_ptr, arg0, 0, DS_ADDR(data_020ffc24));
    func_020aaf08(arg0 + 4);
    DS_FIELD_W(s8, arg0, 0x1C, 0);
    DS_FIELD_W(s8, arg0, 0x1D, 0);
    return arg0;
}
