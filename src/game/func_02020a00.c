/* Converted from lsw2-cpp (func_02020a00) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_02020a00(ds_ptr arg0) {
    DS_FIELD_W(s8, arg0, 0x1D8, (s8) (DS_FIELD_R(s8, arg0, 0x1D8) + 1));
    if (DS_FIELD_R(u16, arg0, 0x212) == 0x143) {
        DS_FIELD_W(s8, arg0, 0x1D8, (s8) DS_FIELD_R(u8, arg0, 0x1DC));
    }
    if ((s32) DS_FIELD_R(s8, arg0, 0x1D8) < (s32) DS_FIELD_R(u8, arg0, 0x1DC)) {
        return;
    }
    if (DS_FIELD_R(u8, arg0, 0x1BC) != 0) {
        return;
    }
    DS_FIELD_W(u8, arg0, 0x1BC, 1U);
    if (DS_FIELD_R(u16, arg0, 0x212) == 0x143) {
        DS_VCALL(arg0, 0x24, s32(*)(ds_ptr, s32, s32, s32, s32), arg0, 0x56, 0, 1, 0);
        return;
    }
    DS_VCALL(arg0, 0x24, s32(*)(ds_ptr, s32, s32, s32, s32), arg0, 0x35, 0, 1, 0);
}
