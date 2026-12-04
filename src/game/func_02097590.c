/* Converted from lsw2-cpp (func_02097590) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

ds_ptr func_02097590(ds_ptr arg0) {
    func_02096b44(arg0);
    DS_FIELD_W(ds_ptr, arg0, 0, DS_ADDR(data_020ff8d4));
    DS_FIELD_W(s16, arg0, 0x2E, 0);
    DS_FIELD_W(s8, arg0, 0x30, 0);
    DS_FIELD_W(s8, arg0, 0x1C, 4);
    return arg0;
}
