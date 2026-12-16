/* Converted from lsw2-cpp (func_0208e7e0) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_0208e7e0(s32 arg0) {
    game_state_clear_substate((ds_ptr) arg0);
    func_02072e54();
    func_0208f014((ds_ptr) arg0);
    func_0200fa74(((u32) DS_GLOBAL(s32, data_027e02a4) * 0x38u) + DS_ADDR(data_021019f4));
    func_020b91c8();
    func_020b909c();
    func_02055c48(1);
}
