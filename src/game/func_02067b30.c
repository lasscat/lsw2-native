/* Converted from lsw2-cpp (func_02067b30) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_02067b30(ds_ptr arg0, s8 arg1, s32 arg2) {
    DS_FIELD_W(s8, arg0, 4, arg1);
    if (arg1 == 0) {
        DS_FIELD_W(s32, arg0, 0, 0);
        return;
    }
    DS_FIELD_W(s32, arg0, 0, arg2);
}
