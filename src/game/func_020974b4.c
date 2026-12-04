/* Converted from lsw2-cpp (func_020974b4) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

ds_ptr func_020974b4(ds_ptr arg0) {
    func_02096b44(arg0);
    DS_FIELD_W(ds_ptr, arg0, 0, DS_ADDR(data_020ff8a4));
    DS_FIELD_W(s8, arg0, 0x2E, 0);
    DS_FIELD_W(s8, arg0, 0x2F, 0);
    DS_FIELD_W(s16, arg0, 0x30, -1);
    DS_FIELD_W(s8, arg0, 0x32, 0);
    DS_FIELD_W(s8, arg0, 0x1C, 2);
    return arg0;
}
