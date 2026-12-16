/* Converted from lsw2-cpp (func_0208ce8c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_0208ce8c(ds_ptr self) {
    func_02093c9c(DS_ADDR(data_0210930c), 1);
    game_state_request_transition(DS_ADDR(data_02102900), 0x35, 1, 0, 0, 0);
}
