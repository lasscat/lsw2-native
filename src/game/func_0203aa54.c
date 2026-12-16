/* Converted from lsw2-cpp (func_0203aa54) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_0203aa54(ds_ptr arg0) {
    ds_ptr temp_r0;
    ds_ptr temp_r2;
    u16 v;

    DS_FIELD_W(s8, arg0, 0xD, 0);
    temp_r0                    = DS_FIELD_R(ds_ptr, arg0, 4);
    temp_r2                    = temp_r0 + 0x60;
    if (temp_r2 != DS_ADDR(data_020ff9b4)) {
        DS_FIELD_W(s32, temp_r2, 0, (s32) DS_FIELD_R(s32, DS_ADDR(data_020ff9b4), 0));
        DS_FIELD_W(s32, temp_r2, 4, (s32) DS_FIELD_R(s32, DS_ADDR(data_020ff9b4), 4));
        DS_FIELD_W(s32, temp_r2, 8, (s32) DS_FIELD_R(s32, DS_ADDR(data_020ff9b4), 8));
    }
    temp_r0                         = DS_FIELD_R(ds_ptr, arg0, 4);
    DS_FIELD_W(s8, temp_r0, 0x1AD, 1);
    temp_r2                         = DS_FIELD_R(ds_ptr, arg0, 0x10);
    if ((DS_FIELD_R(u32, temp_r2, 0x194) & 0x1c000) != 0 || DS_FIELD_R(u16, temp_r2, 0x212) == 0xd) {
        DS_FIELD_W(s8, arg0, 0x14, 1);
    }
    v = DS_FIELD_R(u16, temp_r2, 0x212);
    if (v == 0xa) {
        DS_FIELD_W(s8, arg0, 0x15, 1);
        return;
    }
    if (v < 0x1a3u) {
        return;
    }
    if (v > 0x1afu) {
        return;
    }
    DS_FIELD_W(s8, arg0, 0xD, 3);
    func_02063ae0(0, 0);
    game_state_request_transition(DS_ADDR(data_02102900), 0x32, 1, 0, 0, 0);
}
