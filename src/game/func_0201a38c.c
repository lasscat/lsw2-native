/* Converted from lsw2-cpp (func_0201a38c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_0201a38c(ds_ptr arg0, s16 arg1) {
    if (DS_FIELD_R(s32, arg0, 0xD4) == 0) {
        return;
    }
    DS_FIELD_W(s32, arg0, 8, (s32) (DS_FIELD_R(s32, arg0, 8) | 8));
    DS_FIELD_W(s16, arg0, 0xEC, arg1);
    DS_FIELD_W(s16, arg0, 0xEE, func_0205a398(DS_FIELD_R(s32, arg0, 0xD4)));
    DS_FIELD_W(s16, arg0, 0xF0, 0);
    DS_FIELD_W(s16, arg0, 0xF2, 0);
}
