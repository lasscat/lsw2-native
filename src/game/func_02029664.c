/* Converted from lsw2-cpp (func_02029664) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_02029664(ds_ptr arg0, ds_ptr arg1) {
    if ((arg0 + 0x70) != arg1) {
        DS_FIELD_W(s32, arg0, 0x70, (s32) DS_FIELD_R(s32, arg1, 0));
        DS_FIELD_W(s32, arg0, 0x74, (s32) DS_FIELD_R(s32, arg1, 4));
        DS_FIELD_W(s32, arg0, 0x78, (s32) DS_FIELD_R(s32, arg1, 8));
    }
    DS_FIELD_W(s8, arg0, 0x8F, 1);
    func_0202969c(arg0, 1);
}
