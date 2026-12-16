/* Converted from lsw2-cpp (func_020707a4) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_020707a4(ds_ptr self) {
    ds_ptr mgr;
    DS_UNUSED(self);
    mgr = DS_GLOBAL(ds_ptr, data_0210b348);
    DS_VCALL(mgr, 0x04u, void (*)(ds_ptr), mgr);
    mgr = DS_GLOBAL(ds_ptr, data_0210b348);
    if (DS_VCALL(mgr, 0x50u, s32 (*)(ds_ptr), mgr) == 0) {
        mgr = DS_GLOBAL(ds_ptr, data_0210b348);
        DS_VCALL(mgr, 0x08u, void (*)(ds_ptr), mgr);
        do {
            mgr = DS_GLOBAL(ds_ptr, data_0210b348);
        } while (DS_VCALL(mgr, 0x50u, s32 (*)(ds_ptr), mgr) == 0);
    }
    DS_GLOBAL(u32, data_027e02a8) &= ~0x40u;
    if (DS_GLOBAL(s32, data_021092f4) != 0) {
        func_0205e84c(DS_GLOBAL(s32, data_021092f4));
    }
    DS_GLOBAL(s32, data_021092f4) = 0;
    game_input_set_player_count(DS_ADDR(data_021027f8), 1);
    game_save_set_flag((s32)DS_ADDR(data_02104d90), 0xB, 0);
}
