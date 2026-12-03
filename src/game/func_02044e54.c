/* Converted from lsw2-cpp (func_02044e54) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

ds_ptr func_02044e54(ds_ptr arg0) {
    func_0202d900();
    DS_FIELD_W(ds_ptr, arg0, 0, DS_ADDR(data_020fe2ac));
    DS_FIELD_W(s16, arg0, 0x10, 0);
    DS_FIELD_W(s8, arg0, 0x12, 0);
    return arg0;
}
