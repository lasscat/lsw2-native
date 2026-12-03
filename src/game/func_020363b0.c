/* Converted from lsw2-cpp (func_020363b0) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

s32 func_020363b0(ds_ptr arg0, s32 arg1) {
    if (DS_FIELD_R(u8, arg0, 0x30) != 6 || DS_FIELD_R(s32, arg0, 0x60) != 0) {
        return 5;
    }
    if (DS_FIELD_R(s32, arg0, 0x54) == 0) {
        DS_FIELD_W(s32, arg0, 0x54, arg1);
        return 0;
    }
    if (DS_FIELD_R(s32, arg0, 0x58) == 0) {
        DS_FIELD_W(s32, arg0, 0x58, arg1);
        return 1;
    }
    return 5;
}
