/* Converted from lsw2-cpp (func_0206ea94) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_0206ea94(ds_ptr arg0) {
    switch (DS_FIELD_R(s32, arg0, 0x68)) {
        case 0:
            func_0206eb90(arg0);
            return;
        case 4:
            func_0208896c(DS_ADDR(data_02104df4));
            func_02093c6c(DS_ADDR(data_0210930c), 0);
            if (DS_FIELD_R(s32, arg0, 0x6C) == 7) {
                game_state_request_transition(DS_ADDR(data_02102900), 0x20, 1, 0, 1, 0);
            } else {
                game_state_request_transition(DS_ADDR(data_02102900), 4, 0, 0x11, 0xE, 0);
                game_state_request_transition(DS_ADDR(data_02102900), 0x30, 1, 0, 0, 0);
            }
            DS_FIELD_W(s32, arg0, 0x68, 0xE);
            return;
        case 0xE:
            return;
    }
}
