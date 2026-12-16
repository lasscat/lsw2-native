/* Converted from lsw2-cpp (func_020855ac) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void game_save_add_studs(ds_ptr arg0, s32 arg1) {
    s32 temp_r1;
    s32 temp_r3;
    s32 temp_r3_2;

    temp_r3                   = DS_FIELD_R(s32, arg0, 0) + arg1;
    DS_FIELD_W(s32, arg0, 0, temp_r3);
    if (temp_r3 > 0x98967F) {
        DS_FIELD_W(s32, arg0, 0, 0x98967F);
    } else if (temp_r3 < 0) {
        DS_FIELD_W(s32, arg0, 0, 0);
    }
    temp_r3_2                 = DS_FIELD_R(s32, arg0, 8) + arg1;
    DS_FIELD_W(s32, arg0, 8, temp_r3_2);
    if (temp_r3_2 > 0x98967F) {
        DS_FIELD_W(s32, arg0, 8, 0x98967F);
    } else if (temp_r3_2 < 0) {
        DS_FIELD_W(s32, arg0, 8, 0);
    }
    if (arg1 <= 0) {
        return;
    }
    temp_r1                   = DS_FIELD_R(s32, arg0, 4) + arg1;
    DS_FIELD_W(s32, arg0, 4, temp_r1);
    if (temp_r1 > 0x98967F) {
        DS_FIELD_W(s32, arg0, 4, 0x98967F);
    }
}
