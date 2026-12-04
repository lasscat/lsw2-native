/* Converted from lsw2-cpp (func_02062fe0) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

s32 func_02062fe0(s32 arg0) {
    u32 temp_r4;
    ds_ptr entry_va;

    func_020631fc(arg0);
    temp_r4  = (u32)arg0 * 0xCu;
    entry_va = DS_ADDR(data_02104388) + temp_r4;
    func_02085d94((s32)DS_ADDR(data_02104d90), entry_va);
    DS_FIELD_W(u32, entry_va, 0, 0xFDDB597Du);
    func_020632b4((s32)entry_va, 0xC);
    func_0206325c((ds_ptr)arg0);
    DS_FIELD_W(u8, DS_ADDR(data_021043ac) + (u32)arg0, 0, 0u);
    if (func_02063444(arg0) != 0) {
        return 0;
    }
    return 2;
}
