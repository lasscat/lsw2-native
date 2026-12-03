/* Converted from lsw2-cpp (func_020291d4) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_020291d4(ds_ptr arg0, u32 arg1) {
    u16 temp_r1;
    u16 temp_r1_2;

    if (arg0 == NULL) {
        return;
    }
    DS_FIELD_W(u16, arg0, 0x5CE, (u16) (DS_FIELD_R(u16, arg0, 0x5CE) | (arg1 & 0xFFFF)));
    temp_r1                       = DS_FIELD_R(u16, arg0, 0x5CE);
    DS_FIELD_W(s16, arg0, 0x5D2, (s16) (temp_r1 & (temp_r1 ^ DS_FIELD_R(u16, arg0, 0x5D0))));
    temp_r1_2                     = DS_FIELD_R(u16, arg0, 0x5D0);
    DS_FIELD_W(s16, arg0, 0x5D4, (s16) (temp_r1_2 & (DS_FIELD_R(u16, arg0, 0x5CE) ^ temp_r1_2)));
}
