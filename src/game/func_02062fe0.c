/* Converted from lsw2-cpp (func_02062fe0) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

s32 game_save_reset_slot(s32 arg0) {
    u32 temp_r4;
    ds_ptr entry_va;

    game_save_begin_stream(arg0);
    temp_r4  = (u32)arg0 * 0xCu;
    entry_va = DS_ADDR(data_02104388) + temp_r4;
    game_save_init_slot_record((s32)DS_ADDR(data_02104d90), entry_va);
    DS_FIELD_W(u32, entry_va, 0, 0xFDDB597Du);
    game_save_stream_write((s32)entry_va, 0xC);
    game_save_finalize_stream((ds_ptr)arg0);
    DS_FIELD_W(u8, DS_ADDR(data_021043ac) + (u32)arg0, 0, 0u);
    if (func_02063444(arg0) != 0) {
        return 0;
    }
    return 2;
}
