/* Converted from lsw2-cpp (func_02068428) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

ds_ptr func_02068428(ds_ptr arg0) {
    DS_FIELD_W(ds_ptr, arg0, 0, DS_ADDR(data_020fe790));
    func_020536a8(DS_FIELD_R(s32, arg0, 0x18), 0);
    func_0205365c(DS_FIELD_R(s32, arg0, 0x18), 0);
    func_0205e8bc(arg0 + 0xC);
    func_0205e84c(arg0);
    return arg0;
}
