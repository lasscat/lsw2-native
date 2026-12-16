/* Converted from lsw2-cpp (func_0206d334) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_0206d334(ds_ptr arg0) {
    u8 p;

    if (DS_FIELD_R(u8, DS_ADDR(data_02106d90), 0xbb5) != 0) {
        p = DS_FIELD_R(u8, DS_ADDR(data_02107942), 0);
        if (func_02093fd0(p) != func_02093fd0(0xe)) {
            game_state_request_transition((s32)DS_ADDR(data_02102900), 0xf, 0, 0, 0, 0);
            game_state_request_transition((s32)DS_ADDR(data_02102900), 0x1c, 1,
                          (s32)func_02093fd0(p), p,
                          DS_FIELD_R(u8, DS_ADDR(data_02106d90), 0xbb3));
            return;
        } else {
            game_state_request_transition((s32)DS_ADDR(data_02102900), 4, 0, 4, p,
                          DS_FIELD_R(u8, DS_ADDR(data_02106d90), 0xbb3));
        }
    } else {
        p = DS_FIELD_R(u8, DS_ADDR(data_02107942), 0);
        if (func_02093fd0(p) != func_02093fd0(0xe)) {
            game_state_request_transition((s32)DS_ADDR(data_02102900), 4, 0, 0x12, p,
                          DS_FIELD_R(s32, arg0, 8));
        } else {
            game_state_request_transition((s32)DS_ADDR(data_02102900), 4, 0, 4, p,
                          DS_FIELD_R(u8, DS_ADDR(data_02106d90), 0xbb3));
        }
    }
    game_state_request_transition((s32)DS_ADDR(data_02102900), 0x30, 1, 0, 0, 0);
}
