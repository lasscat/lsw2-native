/* Converted from lsw2-cpp (func_020a9d78) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_020a9d78(ds_ptr arg0, ds_ptr arg1, s32 arg2) {
    s16 temp_r5;
    s16 temp_r6;

    temp_r6                   = DS_FIELD_R(s16, func_02067b48(DS_FIELD_R(s32, arg1, 0x21C), arg2), 4);
    temp_r5                   = DS_FIELD_R(s16, func_02067b48(DS_FIELD_R(s32, arg1, 0x21C), arg2), 2);
    DS_FIELD_W(s32, arg0, 0, (s32) (DS_FIELD_R(s16, func_02067b48(DS_FIELD_R(s32, arg1, 0x21C), arg2), 0) << 0xC));
    DS_FIELD_W(s32, arg0, 4, (s32) (temp_r5 << 0xC));
    DS_FIELD_W(s32, arg0, 8, (s32) (temp_r6 << 0xC));
}
