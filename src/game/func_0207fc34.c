/* Converted from lsw2-cpp (func_0207fc34) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

s32 func_0207fc34(ds_ptr arg0) {
    s32 temp_r1;

    if (DS_FIELD_R(s32, DS_FIELD_R(ds_ptr, arg0, 4), 8) & 0x802) {
        return 1;
    }
    temp_r1 = DS_FIELD_R(s32, arg0, 8);
    if (temp_r1 < (s32) DS_FIELD_R(u16, arg0, 0xC)) {
        DS_FIELD_W(s32, arg0, 8, (s32) (temp_r1 + 1));
    } else {
        DS_FIELD_W(s32, arg0, 8, 0);
        DS_FIELD_W(s16, arg0, 0xE, (s16) (DS_FIELD_R(s16, arg0, 0xE) - 1));
        func_02005854(DS_FIELD_R(ds_ptr, arg0, 4), 0, 0, 5, 0);
        if ((s32) DS_FIELD_R(s16, arg0, 0xE) <= 0) {
            return 1;
        }
    }
    return 0;
}
