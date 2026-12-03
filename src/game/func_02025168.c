/* Converted from lsw2-cpp (func_02025168) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

s32 func_02025168(ds_ptr arg0, s32 arg1) {
    if ((DS_FIELD_R(u8, arg0, 0x1BC) == 1) && (DS_FIELD_R(u8, arg0, 0x236) == 0)) {
        DS_FIELD_W(u8, arg0, 0x1BC, 2U);
        DS_FIELD_W(u8, arg0, 0x236, 2U);
        DS_FIELD_W(s32, arg0, 0x238, arg1);
        return 1;
    }
    return 0;
}
