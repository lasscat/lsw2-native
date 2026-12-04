/* Converted from lsw2-cpp (func_020a9920) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_020a9920(ds_ptr arg0) {
    func_020a99a8(arg0);
    if ((arg0 + 0x29C) != DS_ADDR(data_020ff9b4)) {
        DS_FIELD_W(s32, arg0, 0x29C, (s32) DS_FIELD_R(s32, DS_ADDR(data_020ff9b4), 0));
        DS_FIELD_W(s32, arg0, 0x2A0, (s32) DS_FIELD_R(s32, DS_ADDR(data_020ff9b4), 4));
        DS_FIELD_W(s32, arg0, 0x2A4, (s32) DS_FIELD_R(s32, DS_ADDR(data_020ff9b4), 8));
    }
    DS_FIELD_W(s8, arg0, 0x23E, 1);
}
