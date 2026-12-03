/* Converted from lsw2-cpp (func_0207d59c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

ds_ptr func_0207d59c(ds_ptr arg0) {
    DS_FIELD_W(s32, arg0, 8, 0);
    DS_FIELD_W(s32, arg0, 0x10, 0);
    func_0205e874(arg0 + 0x14, 0x20);
    DS_FIELD_W(s8, arg0, 0x25, 0);
    DS_FIELD_W(s8, arg0, 0x27, 4);
    DS_FIELD_W(s32, arg0, 0x2C, 0x8C);
    DS_FIELD_W(s32, arg0, 0x38, 0);
    DS_FIELD_W(s32, arg0, 0x3C, 0);
    return arg0;
}
