/* Converted from lsw2-cpp (func_0207da48) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_0207da48(s32 arg0) {
    ds_ptr b;
    ds_ptr a;
    u32 v;

    a  = DS_ADDR(data_02107942);
    *DS_PTR(u8, a) = func_02094068(DS_FIELD_R(s32, arg0, 0));
    b  = DS_ADDR(data_02107943);
    *DS_PTR(u8, b) = func_02094078(DS_FIELD_R(s32, arg0, 0));
    func_0207f2b0(arg0);
    v = DS_FIELD_R(u32, arg0, 0);
    if (v >= 15) {
        func_0205365c(DS_FIELD_R(s32, arg0, 0x10), 0);
        DS_FIELD_W(u8, arg0, 0x27, 6);
        game_save_set_flag(DS_ADDR(data_02104d90), 0xA, 0);
        game_state_request_transition(DS_ADDR(data_02102900), 0xF, 0, 0, 0, 0);
        game_state_request_transition(DS_ADDR(data_02102900), 0x1C, 1, 0x1A, 0xE, 0);
    } else {
        if (func_02085d20(DS_ADDR(data_02104d90), 0) != 0) {
            func_0205365c(DS_FIELD_R(s32, arg0, 0x10), 0);
            DS_FIELD_W(u8, arg0, 0x27, 6);
            game_save_set_flag(DS_ADDR(data_02104d90), 0xA, 0);
            game_state_request_transition(DS_ADDR(data_02102900), 4, 0, 4, *DS_PTR(u8, a), *DS_PTR(u8, b));
            game_state_request_transition(DS_ADDR(data_02102900), 0x30, 1, 0, 0, 0);
        } else {
            game_state_request_transition(DS_ADDR(data_02102900), 0x1F, 0, 2, 0, 0);
        }
    }
}
