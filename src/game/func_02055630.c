/* Converted from lsw2-cpp (func_02055630) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_02055630(ds_ptr arg0) {
    s32 temp_r2;

    temp_r2                   = DS_FIELD_R(s32, arg0, 4) + 1;
    DS_FIELD_W(s32, arg0, 4, temp_r2);
    if (temp_r2 <= (s32) DS_FIELD_R(s32, arg0, 0x10)) {
        return;
    }
    DS_FIELD_W(s32, arg0, 4, (s32) DS_FIELD_R(s32, arg0, 0xC));
    DS_FIELD_W(s32, arg0, 8, (s32) (DS_FIELD_R(s32, arg0, 8) + 1));
}
