/* Converted from lsw2-cpp (func_02074c9c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

ds_ptr func_02074c9c(ds_ptr arg0) {
    DS_FIELD_W(s32, arg0, 0, 0);
    DS_FIELD_W(s32, arg0, 4, 0);
    DS_FIELD_W(s32, arg0, 8, 0);
    DS_FIELD_W(s32, arg0, 0xC, 0);
    func_020755d8(arg0 + 0x10);
    DS_FIELD_W(s32, arg0, 0x20, 0);
    return arg0;
}
