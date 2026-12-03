/* Converted from lsw2-cpp (func_02006ad0) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_02006ad0(s32 arg0, s32 arg1) {
    s16 temp_r2;

    DS_FIELD_W(s16, arg0, 0x6B6, (s16) (DS_FIELD_R(s16, arg0, 0x6B6) + (u8) arg1));
    temp_r2                       = DS_FIELD_R(s16, arg0, 0x6B8);
    if ((s32) DS_FIELD_R(s16, arg0, 0x6B6) > (s32) temp_r2) {
        DS_FIELD_W(s16, arg0, 0x6B6, temp_r2);
    }
}
