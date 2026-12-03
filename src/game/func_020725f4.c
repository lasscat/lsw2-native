/* Converted from lsw2-cpp (func_020725f4) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

ds_ptr func_020725f4(ds_ptr arg0) {
    DS_FIELD_W(ds_ptr, arg0, 0, DS_ADDR(data_020feb50));
    func_0205e5b0(DS_FIELD_R(s32, arg0, 0x28));
    func_0205e84c(arg0);
    return arg0;
}
