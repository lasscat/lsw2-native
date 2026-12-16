/* Converted from lsw2-cpp (func_02085e88) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

s32 game_save_load_slot(s32 arg0, s8 arg1) {
    ds_ptr sp_mark;
    ds_ptr sp0_va;

    game_save_reset_state((ds_ptr)arg0);
    DS_GLOBAL(u32, data_027e02a8) |= 0x100u;
    DS_FIELD_W(s8, DS_ADDR(data_02104364), 0x4E, arg1);
    if (game_save_read_slot_checked((s32)arg1) == 0) {
        return 0;
    }
    game_save_read_slot_record((ds_ptr)arg0, DS_ADDR(data_02104388) + (u32)((s32)arg1 * 0xC));
    func_0208f108((s32)((u32)arg0 + 4u + (u32)DS_FIELD_R(u8, DS_ADDR(data_021027f8), 0x2A) * 0xCu));
    func_0208c830((s32)((u32)arg0 + 0x34u));
    game_save_stream_read((s32)((u32)arg0 + 0x52u), 0x12);
    game_save_stream_read((s32)((u32)arg0 + 0x4488u), 8);
    game_save_stream_read((s32)((u32)arg0 + 0x44CCu), 0xD);
    game_save_stream_read((s32)((u32)arg0 + 0x44DCu), 0xD);
    game_save_stream_read((s32)((u32)arg0 + 0x44ECu), 0x20);
    game_save_stream_read((s32)((u32)arg0 + 0x450Cu), 5);
    game_save_stream_read((s32)((u32)arg0 + 0x4514u), 4);
    game_save_stream_read((s32)((u32)arg0 + 0x4518u), 4);
    game_save_stream_read((s32)((u32)arg0 + 0x451Cu), 3);
    game_save_stream_read((s32)((u32)arg0 + 0x4520u), 3);
    sp_mark = ds_stack_mark();
    sp0_va  = ds_stack_alloc(4u);
    game_save_stream_read((s32)sp0_va, 4);
    ds_stack_restore(sp_mark);
    return 1;
}
