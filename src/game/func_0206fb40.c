/* Converted from lsw2-cpp (func_0206fb40) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_0206fb40(ds_ptr arg0) {
    if ((u32) DS_FIELD_R(u8, DS_ADDR(data_021027f8), 0x29) > 1U) {
        func_020b04f0(DS_ADDR(data_0210794c), 0xC, 0, 0xFF);
        DS_FIELD_W(s32, arg0, 0x8C, 0xA);
        return;
    }
    func_02072bc8();
    game_state_request_transition(DS_ADDR(data_02102900), 0x20, 1, 0, 0, 0);
}
