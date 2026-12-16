/* Converted from lsw2-cpp (func_0208f014) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_0208f014(ds_ptr self) {
    func_0200faf8();
    game_state_push_slot(0);
    func_0200faf8();
    game_state_pop_slot();
}
