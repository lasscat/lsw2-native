/* Converted from lsw2-cpp (func_0200d6d0) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_0200d6d0(s32 a0, s32 a1, s32 a2) {
    DS_FIELD_W(s32, (ds_ptr) a0, 0x0, DS_FIELD_R(s32, (ds_ptr) a1, 0x0));
    DS_FIELD_W(s32, (ds_ptr) a0, 0x4, a2);
    DS_FIELD_W(s32, (ds_ptr) a0, 0x8, DS_FIELD_R(s32, (ds_ptr) a1, 0x8));
}
