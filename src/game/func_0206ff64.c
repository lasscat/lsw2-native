/* Converted from lsw2-cpp (func_0206ff64) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_0206ff64(ds_ptr self) {
    switch (DS_FIELD_R(s32, self, 0x8c)) {
        case 0:
            func_02070248(self);
            break;
        case 9:
            func_0207009c(self);
            break;
        case 4:
            if (DS_FIELD_R(s32, DS_ADDR(data_02102900), 0x28) == 0x30) {
                func_02087044(DS_ADDR(data_02104d90));
                game_state_request_transition(DS_ADDR(data_02102900), 0x30, 1, 0, 1, 0);
            } else {
                game_state_request_transition(DS_ADDR(data_02102900), 0x20, 1, 0, 1, 0);
            }
            break;
        case 0xe:
            game_state_request_transition(DS_ADDR(data_02102900), 0xf, 0, 0, 0, 0);
            game_state_request_transition(DS_ADDR(data_02102900), 0x26, 1, 0, DS_FIELD_R(s32, self, 0x90), 0);
            DS_FIELD_W(s32, DS_ADDR(data_02102900), 0x84, 1);
            DS_FIELD_W(s32, DS_ADDR(data_02102900), 0x64, 1);
            break;
    }
    func_02072f94();
}
