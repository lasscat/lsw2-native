/* Converted from lsw2-cpp (func_02067fd8) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_02067fd8(ds_ptr arg0) {
    func_0206802c(arg0);
    if (DS_FIELD_R(s8, arg0, 0x38) == -1) {
        return;
    }
    game_state_push_slot(1);
    func_0200fa74((DS_GLOBAL(s32, data_027e02a4) * 0x38) + DS_ADDR(data_021019f4));
    game_state_pop_slot();
    DS_FIELD_W(s8, arg0, 0x38, -1);
}
