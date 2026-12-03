/* Converted from lsw2-cpp (func_02028010) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_02028010(s32 arg0, s32 arg1, s32 arg2) {
    u16 temp_r2;
    u16 temp_r2_2;

    if (DS_FIELD_R(s32, arg0, 0) & arg2) {
        return;
    }
    DS_FIELD_W(s32, arg0, 4, (s32) (DS_FIELD_R(s32, arg0, 4) | arg2));
    DS_FIELD_W(u16, arg1, 0x5CE, (u16) (DS_FIELD_R(u16, arg1, 0x5CE) | (u16) arg2));
    temp_r2                       = DS_FIELD_R(u16, arg1, 0x5CE);
    DS_FIELD_W(s16, arg1, 0x5D2, (s16) (temp_r2 & (temp_r2 ^ DS_FIELD_R(u16, arg1, 0x5D0))));
    temp_r2_2                     = DS_FIELD_R(u16, arg1, 0x5D0);
    DS_FIELD_W(s16, arg1, 0x5D4, (s16) (temp_r2_2 & (DS_FIELD_R(u16, arg1, 0x5CE) ^ temp_r2_2)));
}
