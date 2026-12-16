/* Converted from lsw2-cpp (func_02072bc8) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_02072bc8(void) {
    ds_ptr mgr;
    func_0209b7cc(DS_FIELD_R(ds_ptr, DS_ADDR(data_02106d90), 0xAD0u));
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
    game_save_set_flag((s32)DS_ADDR(data_02104d90), 0xB, 0);
    if (DS_GLOBAL(s32, data_021092f4) != 0) {
        func_0205e84c(DS_GLOBAL(s32, data_021092f4));
    }
    DS_GLOBAL(s32, data_021092f4) = 0;
    DS_FIELD_W(s8, DS_ADDR(data_021027f8), 0x2Au, 0);
    game_input_set_player_count(DS_ADDR(data_021027f8), 1);
    func_02073054(-1);
    func_020730d0(-1);
    game_input_clear_all_records((s32)DS_ADDR(data_021027f8));
    func_020b11b0(DS_FIELD_R(s32, DS_ADDR(data_02106d90), 0xBB8u));
    func_020871f0((s32)DS_ADDR(data_02104d90));
}
