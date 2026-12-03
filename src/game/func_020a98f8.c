/* Converted from lsw2-cpp (func_020a98f8) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_020a98f8(ds_ptr arg0, ds_ptr arg1) {
    if ((arg0 + 0x1F0) == arg1) {
        return;
    }
    DS_FIELD_W(s32, arg0, 0x1F0, (s32) DS_FIELD_R(s32, arg1, 0));
    DS_FIELD_W(s32, arg0, 0x1F4, (s32) DS_FIELD_R(s32, arg1, 4));
    DS_FIELD_W(s32, arg0, 0x1F8, (s32) DS_FIELD_R(s32, arg1, 8));
}
