/* Converted from lsw2-cpp (func_0201cd3c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_0201cd3c(ds_ptr arg0, ds_ptr arg1, s8 arg2) {
    DS_FIELD_W(s32, arg0, 0, (s32) DS_FIELD_R(s32, arg1, 0));
    DS_FIELD_W(s32, arg0, 4, (s32) DS_FIELD_R(s32, arg1, 4));
    DS_FIELD_W(s32, arg0, 8, (s32) DS_FIELD_R(s32, arg1, 8));
    DS_FIELD_W(s32, arg0, 0xC, 0);
    DS_FIELD_W(s32, arg0, 0x10, 0);
    DS_FIELD_W(s32, arg0, 0x14, 0);
    DS_FIELD_W(s32, arg0, 0x18, 0);
    DS_FIELD_W(s16, arg0, 0x1C, 0);
    DS_FIELD_W(s16, arg0, 0x1E, 0);
    DS_FIELD_W(s16, arg0, 0x20, 0);
    DS_FIELD_W(s8, arg0, 0x22, 0);
    DS_FIELD_W(s8, arg0, 0x23, arg2);
    DS_FIELD_W(s8, arg0, 0x24, 0);
    DS_FIELD_W(s8, arg0, 0x25, 0);
}
