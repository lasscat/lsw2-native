/* Converted from lsw2-cpp (func_02016bf4) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_02016bf4(ds_ptr arg0) {
    DS_FIELD_W(s8, arg0, 0x1D8, (s8) (DS_FIELD_R(s8, arg0, 0x1D8) - 1));
    if (DS_FIELD_R(u16, arg0, 0x212) != 0x143) {
        return;
    }
    if ((s32) DS_FIELD_R(s8, arg0, 0x1D8) < 0) {
        DS_FIELD_W(s8, arg0, 0x1D8, 0);
    }
}
