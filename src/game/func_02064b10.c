/* Converted from lsw2-cpp (func_02064b10) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_02064b10(ds_ptr arg0, ds_ptr arg1, ds_ptr arg2) {
    DS_FIELD_W(s16, arg0, 4, (s16) DS_FIELD_R(s16, arg1, 0));
    DS_FIELD_W(s16, arg0, 6, (s16) DS_FIELD_R(s16, arg1, 2));
    DS_FIELD_W(s16, arg0, 8, (s16) DS_FIELD_R(s16, arg2, 0));
    DS_FIELD_W(s16, arg0, 0xA, (s16) DS_FIELD_R(s16, arg2, 2));
    DS_FIELD_W(s8, arg0, 0, 1);
}
