/* Converted from lsw2-cpp (func_02066db8) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

ds_ptr func_02066db8(ds_ptr arg0) {
    if (DS_FIELD_R(s32, arg0, 8) != 0) {
        func_0205e860(DS_FIELD_R(s32, arg0, 0x10));
        DS_FIELD_W(s32, arg0, 8, 0);
        DS_FIELD_W(s32, arg0, 0xC, 0);
        DS_FIELD_W(s32, arg0, 0x10, 0);
    }
    return arg0;
}
