/* Converted from lsw2-cpp (func_0206d00c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_0206d00c(s32 arg0, s32 arg1) {
    func_02093c6c(DS_ADDR(data_0210930c), arg1);
    if (arg1 != 0) {
        func_0200fae8();
        game_state_push_slot(DS_GLOBAL(s32, data_027e02a4) ^ 1);
        func_0200fae8();
        game_state_pop_slot();
        return;
    }
    func_0200faf8();
    game_state_push_slot(DS_GLOBAL(s32, data_027e02a4) ^ 1);
    func_0200faf8();
    game_state_pop_slot();
}
