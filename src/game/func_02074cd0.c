/* Converted from lsw2-cpp (func_02074cd0) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_02074cd0(ds_ptr arg0, s32 arg1, ds_ptr arg2) {
    DS_FIELD_W(s32, arg0, 0, arg1);
    if ((arg0 + 4) != arg2) {
        DS_FIELD_W(s32, arg0, 4, (s32) DS_FIELD_R(s32, arg2, 0));
        DS_FIELD_W(s32, arg0, 8, (s32) DS_FIELD_R(s32, arg2, 4));
        DS_FIELD_W(s32, arg0, 0xC, (s32) DS_FIELD_R(s32, arg2, 8));
    }
    DS_FIELD_W(s32, arg0, 0x20, 0);
    func_02075640(arg0 + 0x10);
    func_02074d1c(arg0);
}
