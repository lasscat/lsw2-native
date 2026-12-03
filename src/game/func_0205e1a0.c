/* Converted from lsw2-cpp (func_0205e1a0) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

ds_ptr func_0205e1a0(ds_ptr arg0, s8 arg1) {
    func_0205ded4(arg0, 0xA);
    DS_FIELD_W(ds_ptr, arg0, 0, DS_ADDR(data_020fe6c0));
    DS_FIELD_W(s8, arg0, 0x21, arg1);
    DS_FIELD_W(s8, arg0, 0x20, 2);
    func_0205dfe8(arg0);
    return arg0;
}
