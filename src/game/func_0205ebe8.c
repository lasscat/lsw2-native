/* Converted from lsw2-cpp (func_0205ebe8) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

ds_ptr func_0205ebe8(ds_ptr arg0) {
    func_0205e624(arg0, 0, 8);
    func_0205e624(arg0 + 8, 0, 0x40);
    func_0205e624(arg0 + 0x48, 0, 0x40);
    DS_FIELD_W(s32, arg0, 0x88, 0);
    DS_FIELD_W(s32, arg0, 0x8C, 0);
    DS_FIELD_W(s32, arg0, 0xD4, 0);
    DS_FIELD_W(s32, arg0, 0xD8, 0);
    DS_FIELD_W(s8, arg0, 0x90, 0);
    DS_FIELD_W(s8, arg0, 0x91, 0);
    DS_FIELD_W(s8, arg0, 0xDC, 0);
    DS_FIELD_W(s8, arg0, 0xDD, 0);
    return arg0;
}
