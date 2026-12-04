/* Converted from lsw2-cpp (func_020982a0) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

ds_ptr func_020982a0(ds_ptr arg0) {
    func_020975f4(arg0);
    DS_FIELD_W(ds_ptr, arg0, 0, DS_ADDR(data_020ff970));
    DS_FIELD_W(s8, arg0, 0x39, 1);
    DS_FIELD_W(s8, arg0, 0x2C, 1);
    return arg0;
}
