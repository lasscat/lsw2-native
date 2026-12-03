/* Converted from lsw2-cpp (func_020b0c74) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

ds_ptr func_020b0c74(ds_ptr arg0) {
    func_02062694(arg0, 0, 0);
    DS_FIELD_W(ds_ptr, arg0, 0, DS_ADDR(data_02100978));
    DS_FIELD_W(s8, arg0, 0xD, 0);
    DS_FIELD_W(s32, arg0, 0x10, 0);
    DS_FIELD_W(s8, arg0, 7, 0);
    DS_FIELD_W(s8, arg0, 6, 0);
    DS_FIELD_W(s8, arg0, 8, 0);
    DS_FIELD_W(s16, arg0, 0xA, func_02062b10(0xFFFF));
    DS_FIELD_W(s8, arg0, 0xC, 0);
    DS_FIELD_W(s8, arg0, 0xE, 1);
    return arg0;
}
