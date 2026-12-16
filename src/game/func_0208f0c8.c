/* Converted from lsw2-cpp (func_0208f0c8) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_0208f0c8(s32 arg0) {
    ds_ptr sp_mark = ds_stack_mark();
    ds_ptr sp0_va = ds_stack_alloc(4u);

    DS_FIELD_W(s32, sp0_va, 0, game_save_get_studs((ds_ptr)arg0));
    game_save_stream_write((s32)sp0_va, 4);
    DS_FIELD_W(s32, sp0_va, 0, game_save_get_level_studs(arg0));
    game_save_stream_write((s32)sp0_va, 4);
    ds_stack_restore(sp_mark);
}
