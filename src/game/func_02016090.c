/* Converted from lsw2-cpp (func_02016090) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_02016090(ds_ptr arg0, ds_ptr arg1) {
    ds_ptr temp_r1;

    temp_r1 = DS_FIELD_R(ds_ptr, arg1, 0);
    if (DS_FIELD_R(u16, temp_r1, 0xC) != 1) {
        return;
    }
    if (func_0204a880(temp_r1 + 0x5CE) == 0) {
        return;
    }
    if (DS_FIELD_R(u16, arg0, 0x212) != 0x1B) {
        return;
    }
    if (DS_FIELD_R(u16, arg0, 0x210) & 2) {
        return;
    }
    DS_FIELD_W(s16, arg0, 0x1BE, 0xF);
    DS_FIELD_W(u16, arg0, 0x210, (u16) (DS_FIELD_R(u16, arg0, 0x210) | 2));
}
